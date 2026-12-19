# Inter-Process Communication Contract (Draft v1)

The GUI-to-worker and module-to-module payload format is **newline-delimited JSON (NDJSON)**: exactly one complete JSON object per line. A receiver must handle partial reads, multiple messages in one read, malformed JSON, EOF and peer shutdown. Do not assume one `read()` equals one complete message.

## Common fields

| Field | Purpose |
|---|---|
| `version` | Protocol version; currently `1` |
| `request_id` | Correlates a request and response |
| `source` | Sending component (`gui`, `catalogue`, `circulation`, `search`) |
| `destination` | Intended receiver |
| `action` | Operation name |
| `payload` | Operation-specific data |
| `status` | Response status, such as `ok` or `error` |

## FIFO names from the proposal

| FIFO | Direction | Purpose |
|---|---|---|
| `cat2circ` | Catalogue → Circulation | Book record and availability updates |
| `circ2cat` | Circulation → Catalogue | Borrow/return request and status |
| `cat2search` | Catalogue → Search | New or updated book records / deletion events |
| `search2cat` | Search → Catalogue | Book ID lookup requests |

Create FIFOs in a controlled runtime directory (not the source tree), set restrictive permissions, and remove only FIFOs created by this application during orderly shutdown. Agree on FIFO open order and nonblocking/poll behavior before implementing both ends.

## Example message (illustrative contract only)

```json
{"version":1,"request_id":"req-0001","source":"circulation","destination":"catalogue","action":"borrow_request","payload":{"book_id":"B-100","borrower_id":"S-200"}}
```

This protocol document is a shared interface proposal. Any change must be coordinated across all modules and the GUI before implementation.
