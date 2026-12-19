#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct CsvTable {
    std::vector<std::string> header;
    std::vector<std::vector<std::string>> rows;
};

struct Series {
    std::string name;
    std::vector<double> values;
    std::string color;
};

static std::vector<std::string> splitCsvLine(const std::string &line)
{
    // Project experiment CSV files contain simple, unquoted numeric/text fields.
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ','))
        fields.push_back(field);
    return fields;
}

static bool readCsv(const fs::path &path, CsvTable &table)
{
    std::ifstream input(path);
    if (!input) {
        std::cerr << "Cannot read experiment data: " << path << '\n';
        return false;
    }

    std::string line;
    if (!std::getline(input, line)) {
        std::cerr << "CSV is empty: " << path << '\n';
        return false;
    }
    table.header = splitCsvLine(line);

    while (std::getline(input, line)) {
        if (line.empty())
            continue;
        auto row = splitCsvLine(line);
        if (row.size() == table.header.size())
            table.rows.push_back(std::move(row));
    }

    if (table.rows.empty()) {
        std::cerr << "CSV has no data rows: " << path << '\n';
        return false;
    }
    return true;
}

static int columnIndex(const CsvTable &table, const std::string &name)
{
    const auto it = std::find(table.header.begin(), table.header.end(), name);
    return it == table.header.end() ? -1 : static_cast<int>(it - table.header.begin());
}

static bool numericColumn(const CsvTable &table, int column, std::vector<double> &values)
{
    if (column < 0)
        return false;
    values.clear();
    try {
        for (const auto &row : table.rows)
            values.push_back(std::stod(row.at(static_cast<std::size_t>(column))));
    } catch (const std::exception &) {
        return false;
    }
    return true;
}

static std::string xmlEscape(const std::string &value)
{
    std::string result;
    for (const char ch : value) {
        switch (ch) {
        case '&': result += "&amp;"; break;
        case '<': result += "&lt;"; break;
        case '>': result += "&gt;"; break;
        case '"': result += "&quot;"; break;
        case '\'': result += "&apos;"; break;
        default: result += ch; break;
        }
    }
    return result;
}

static std::string numberLabel(double value)
{
    std::ostringstream output;
    if (std::abs(value) >= 100.0)
        output << std::fixed << std::setprecision(0) << value;
    else if (std::abs(value) >= 10.0)
        output << std::fixed << std::setprecision(1) << value;
    else
        output << std::fixed << std::setprecision(2) << value;
    return output.str();
}

static bool drawLineChart(const fs::path &destination,
                          const std::string &title,
                          const std::string &subtitle,
                          const std::string &xLabel,
                          const std::string &yLabel,
                          const std::vector<std::string> &categories,
                          const std::vector<Series> &series)
{
    if (categories.empty() || series.empty())
        return false;
    for (const auto &item : series) {
        if (item.values.size() != categories.size()) {
            std::cerr << "Series length mismatch while drawing " << destination << '\n';
            return false;
        }
    }

    constexpr double width = 960.0;
    constexpr double height = 620.0;
    constexpr double left = 92.0;
    constexpr double right = 42.0;
    constexpr double top = 112.0;
    constexpr double bottom = 148.0;
    const double plotWidth = width - left - right;
    const double plotHeight = height - top - bottom;

    double maxValue = 0.0;
    for (const auto &item : series)
        for (const double value : item.values)
            maxValue = std::max(maxValue, value);
    if (maxValue <= 0.0)
        maxValue = 1.0;
    maxValue *= 1.12;

    std::error_code ec;
    fs::create_directories(destination.parent_path(), ec);
    if (ec) {
        std::cerr << "Cannot create graph directory: " << ec.message() << '\n';
        return false;
    }
    std::ofstream svg(destination);
    if (!svg) {
        std::cerr << "Cannot create SVG: " << destination << '\n';
        return false;
    }

    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"960\" height=\"620\" viewBox=\"0 0 960 620\">\n";
    svg << "<defs><linearGradient id=\"bg\" x1=\"0\" y1=\"0\" x2=\"1\" y2=\"1\"><stop offset=\"0\" stop-color=\"#f8fbff\"/><stop offset=\"1\" stop-color=\"#eef4fa\"/></linearGradient></defs>\n";
    svg << "<rect width=\"960\" height=\"620\" fill=\"url(#bg)\"/>\n";
    svg << "<text x=\"52\" y=\"52\" font-family=\"Ubuntu,Arial,sans-serif\" font-size=\"25\" font-weight=\"700\" fill=\"#18324f\">" << xmlEscape(title) << "</text>\n";
    svg << "<text x=\"52\" y=\"80\" font-family=\"Ubuntu,Arial,sans-serif\" font-size=\"13\" fill=\"#718198\">" << xmlEscape(subtitle) << "</text>\n";

    // Plot background and horizontal grid/tick labels.
    svg << "<rect x=\"" << left << "\" y=\"" << top << "\" width=\"" << plotWidth << "\" height=\"" << plotHeight << "\" rx=\"9\" fill=\"#ffffff\" stroke=\"#e1e9f2\"/>\n";
    for (int tick = 0; tick <= 4; ++tick) {
        const double value = maxValue * tick / 4.0;
        const double y = top + plotHeight - plotHeight * tick / 4.0;
        svg << "<line x1=\"" << left << "\" y1=\"" << y << "\" x2=\"" << (left + plotWidth) << "\" y2=\"" << y << "\" stroke=\"#e9eef5\" stroke-width=\"1\"/>\n";
        svg << "<text x=\"" << (left - 14) << "\" y=\"" << (y + 4) << "\" text-anchor=\"end\" font-family=\"Ubuntu,Arial,sans-serif\" font-size=\"11\" fill=\"#7a899c\">" << numberLabel(value) << "</text>\n";
    }

    const auto xPosition = [&](std::size_t i) {
        if (categories.size() == 1)
            return left + plotWidth / 2.0;
        return left + plotWidth * static_cast<double>(i) / static_cast<double>(categories.size() - 1);
    };
    const auto yPosition = [&](double value) {
        return top + plotHeight - plotHeight * value / maxValue;
    };

    for (std::size_t i = 0; i < categories.size(); ++i) {
        const double x = xPosition(i);
        svg << "<line x1=\"" << x << "\" y1=\"" << top << "\" x2=\"" << x << "\" y2=\"" << (top + plotHeight) << "\" stroke=\"#f1f4f8\" stroke-width=\"1\"/>\n";
        svg << "<text x=\"" << x << "\" y=\"" << (top + plotHeight + 25) << "\" text-anchor=\"middle\" font-family=\"Ubuntu,Arial,sans-serif\" font-size=\"10\" fill=\"#718198\">" << xmlEscape(categories[i]) << "</text>\n";
    }

    for (const auto &item : series) {
        svg << "<polyline fill=\"none\" stroke=\"" << item.color << "\" stroke-width=\"3.5\" stroke-linecap=\"round\" stroke-linejoin=\"round\" points=\"";
        for (std::size_t i = 0; i < item.values.size(); ++i)
            svg << xPosition(i) << ',' << yPosition(item.values[i]) << ' ';
        svg << "\"/>\n";
        for (std::size_t i = 0; i < item.values.size(); ++i) {
            svg << "<circle cx=\"" << xPosition(i) << "\" cy=\"" << yPosition(item.values[i]) << "\" r=\"5\" fill=\"#ffffff\" stroke=\"" << item.color << "\" stroke-width=\"3\"/>\n";
        }
    }

    svg << "<text x=\"" << (left + plotWidth / 2.0) << "\" y=\"" << (height - 76) << "\" text-anchor=\"middle\" font-family=\"Ubuntu,Arial,sans-serif\" font-size=\"12\" font-weight=\"600\" fill=\"#52657d\">" << xmlEscape(xLabel) << "</text>\n";
    svg << "<text x=\"23\" y=\"" << (top + plotHeight / 2.0) << "\" transform=\"rotate(-90 23 " << (top + plotHeight / 2.0) << ")\" text-anchor=\"middle\" font-family=\"Ubuntu,Arial,sans-serif\" font-size=\"12\" font-weight=\"600\" fill=\"#52657d\">" << xmlEscape(yLabel) << "</text>\n";

    double legendX = left;
    for (const auto &item : series) {
        svg << "<line x1=\"" << legendX << "\" y1=\"590\" x2=\"" << (legendX + 24) << "\" y2=\"590\" stroke=\"" << item.color << "\" stroke-width=\"4\" stroke-linecap=\"round\"/>\n";
        svg << "<text x=\"" << (legendX + 32) << "\" y=\"594\" font-family=\"Ubuntu,Arial,sans-serif\" font-size=\"11\" fill=\"#4f6077\">" << xmlEscape(item.name) << "</text>\n";
        legendX += 190.0;
    }

    svg << "</svg>\n";
    return static_cast<bool>(svg);
}

static bool graphFromCsv(const fs::path &csvPath,
                         const fs::path &outputPath,
                         const std::string &title,
                         const std::string &subtitle,
                         const std::string &xName,
                         const std::string &yName,
                         const std::string &categoryColumn,
                         const std::vector<std::pair<std::string, std::string>> &seriesColumns,
                         bool percentages = false)
{
    CsvTable table;
    if (!readCsv(csvPath, table))
        return false;
    const int categoryIndex = columnIndex(table, categoryColumn);
    if (categoryIndex < 0) {
        std::cerr << "Missing category column '" << categoryColumn << "' in " << csvPath << '\n';
        return false;
    }

    std::vector<std::string> categories;
    categories.reserve(table.rows.size());
    for (const auto &row : table.rows)
        categories.push_back(row[static_cast<std::size_t>(categoryIndex)]);

    const std::vector<std::string> colors = {"#167d89", "#345b9a"};
    std::vector<Series> series;
    for (std::size_t i = 0; i < seriesColumns.size(); ++i) {
        std::vector<double> values;
        const int index = columnIndex(table, seriesColumns[i].second);
        if (!numericColumn(table, index, values)) {
            std::cerr << "Missing or invalid numeric column '" << seriesColumns[i].second << "' in " << csvPath << '\n';
            return false;
        }
        if (percentages)
            for (double &value : values)
                value *= 100.0;
        series.push_back({seriesColumns[i].first, std::move(values), colors[i % colors.size()]});
    }
    return drawLineChart(outputPath, title, subtitle, xName, yName, categories, series);
}

int main(int argc, char **argv)
{
    if (argc != 6) {
        std::cerr << "Usage: b12_graph_generator <memory.csv> <scheduling.csv> <cache.csv> <process-group.csv> <graphs-dir>\n";
        return 2;
    }

    const fs::path memoryCsv = argv[1];
    const fs::path schedulingCsv = argv[2];
    const fs::path cacheCsv = argv[3];
    const fs::path processGroupCsv = argv[4];
    const fs::path graphs = argv[5];

    bool ok = true;
    ok &= graphFromCsv(memoryCsv, graphs / "catalogue/first_fit_vs_best_fit.svg",
                       "Memory Allocation: First-Fit vs Best-Fit",
                       "External fragmentation calculated from the experiment output",
                       "Number of records", "External fragmentation (lower is better)",
                       "records", {{"First-Fit", "first_fit_fragmentation"}, {"Best-Fit", "best_fit_fragmentation"}});
    ok &= graphFromCsv(schedulingCsv, graphs / "circulation/fcfs_vs_priority.svg",
                       "CPU Scheduling: FCFS vs Priority",
                       "Average waiting time from the circulation scheduling experiment",
                       "Number of requests", "Average waiting time",
                       "requests", {{"FCFS", "fcfs_average_wait"}, {"Priority", "priority_average_wait"}});
    ok &= graphFromCsv(cacheCsv, graphs / "search/lru_vs_fifo.svg",
                       "Search Cache: LRU vs FIFO",
                       "Hit rate measured from the recorded cache workload",
                       "Cache size", "Cache hit rate (%)",
                       "capacity", {{"LRU", "lru_rate"}, {"FIFO", "fifo_rate"}}, true);
    ok &= graphFromCsv(processGroupCsv, graphs / "extra-feature/process_group_shutdown.svg",
                       "Process-Group Shutdown Performance",
                       "Shutdown duration recorded for the tested worker-group sizes",
                       "Workers in process group", "Shutdown time (ms)",
                       "workers", {{"Shutdown time", "shutdown_time_ms"}});

    if (!ok) {
        std::cerr << "One or more charts could not be generated. Check all four source CSV files.\n";
        return 1;
    }

    std::cout << "Generated four SVG charts from the supplied experiment CSV data in " << graphs << '\n';
    return 0;
}
