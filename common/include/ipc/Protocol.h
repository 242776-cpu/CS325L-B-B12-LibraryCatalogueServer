#ifndef LIBRARY_IPC_PROTOCOL_H
#define LIBRARY_IPC_PROTOCOL_H

// Shared contract for module-to-module and GUI-to-worker messages.
// The agreed wire format is one JSON object per line (NDJSON).
// This header deliberately contains constants only; transport and validation
// are implemented by the owning modules in later milestones.

namespace library::ipc {
inline constexpr int kProtocolVersion = 1;
inline constexpr const char *kCatalogueToCirculationFifo = "cat2circ";
inline constexpr const char *kCatalogueToSearchFifo = "cat2search";
inline constexpr const char *kCirculationToCatalogueFifo = "circ2cat";
inline constexpr const char *kSearchToCatalogueFifo = "search2cat";
inline constexpr const char *kFieldVersion = "version";
inline constexpr const char *kFieldRequestId = "request_id";
inline constexpr const char *kFieldSource = "source";
inline constexpr const char *kFieldDestination = "destination";
inline constexpr const char *kFieldAction = "action";
inline constexpr const char *kFieldPayload = "payload";
inline constexpr const char *kFieldStatus = "status";
} // namespace library::ipc

#endif // LIBRARY_IPC_PROTOCOL_H
