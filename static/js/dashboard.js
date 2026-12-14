const byId = (id) => document.getElementById(id);
function safeText(value) { return String(value ?? "—"); }
function renderSpaces(total, occupied) {
  const root = byId("spaces");
  root.replaceChildren();
  for (let i = 0; i < total; i += 1) {
    const tile = document.createElement("div");
    tile.className = "space" + (i < occupied ? " taken" : "");
    tile.textContent = "P" + String(i + 1).padStart(2, "0");
    tile.title = i < occupied ? "Occupied" : "Available";
    root.appendChild(tile);
  }
}
function renderEvents(events) {
  const root = byId("events");
  root.replaceChildren();
  if (!events || !events.length) {
    const empty = document.createElement("p");
    empty.className = "empty";
    empty.textContent = "No activity recorded yet.";
    root.appendChild(empty);
    return;
  }
  events.slice(0, 8).forEach((event) => {
    const row = document.createElement("div");
    row.className = "event";
    const dot = document.createElement("span");
    dot.className = "event-dot " + (event.kind || "info");
    const message = document.createElement("span");
    message.className = "event-message";
    message.textContent = safeText(event.message);
    const time = document.createElement("time");
    time.className = "event-time";
    time.textContent = safeText(event.time);
    row.append(dot, message, time);
    root.appendChild(row);
  });
}
async function refresh() {
  try {
    const response = await fetch("/status", {cache: "no-store"});
    if (!response.ok) throw new Error("Status request failed");
    const data = await response.json();
    byId("total").textContent = data.total_spaces;
    byId("occupied").textContent = data.occupied;
    byId("available").textContent = data.available;
    byId("barrier").textContent = data.barrier;
    byId("occupied-label").textContent = data.occupied;
    byId("available-label").textContent = data.available;
    byId("percent").textContent = data.occupancy_percent + "% USED";
    byId("progress").style.width = data.occupancy_percent + "%";
    byId("connection").textContent = data.connection;
    byId("connection-detail").textContent = data.connection;
    byId("entry-distance").textContent = data.entry_distance == null ? "—" : data.entry_distance + " cm";
    byId("exit-distance").textContent = data.exit_distance == null ? "—" : data.exit_distance + " cm";
    byId("last-event").textContent = data.last_event || "—";
    byId("barrier-detail").textContent = data.barrier;
    byId("mode").textContent = data.mode === "SIMULATION" ? "DEMO MODE" : "HARDWARE";
    byId("mode-detail").textContent = data.mode;
    byId("updated").textContent = data.last_updated ? new Date(data.last_updated).toLocaleTimeString() : "Awaiting data";
    renderSpaces(data.total_spaces, data.occupied);
    renderEvents(data.events);
  } catch (error) {
    byId("connection").textContent = "UNAVAILABLE";
    byId("connection-detail").textContent = "UNAVAILABLE";
  }
}
refresh();
setInterval(refresh, 2000);
