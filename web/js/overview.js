// This file shows the overview: the devices in the home and the newest readings (WEB-2).

// The first 4 letters of an id say what kind of device it is: BUTN, TEMP, LGHT or DISP
const ICONS = {
    "BUTN": "/icons/button.svg",
    "TEMP": "/icons/sensor.svg",
    "LGHT": "/icons/light.svg",
    "DISP": "/icons/screen.svg"
};

// Gets the devices and readings, and shows them
async function loadOverview() {
    const statusList = document.getElementById("status-device-list"); // Lights and sensors
    const otherList = document.getElementById("other-device-list");   // Buttons and displays

    statusList.textContent = "";
    otherList.textContent = "";

    // GET /api/devices
    const devicesResponse = await callApi("GET", "/api/devices");
    if (!devicesResponse.ok) {
        document.getElementById("overview-message").textContent = "Kunne ikke hente enhederne. Prøv igen.";
        return;
    }

    for (const device of devicesResponse.data) {
        const type = device.deviceId.slice(0, 4);

        // Devices with a status (Tændt, Slukket, 21,5 °C) go in the first box
        if (type === "LGHT" || type === "TEMP") {
            statusList.appendChild(createDeviceRow(device));
        } else {
            otherList.appendChild(createDeviceRow(device));
        }
    }

    // Hide a box if it is empty
    statusList.hidden = statusList.childElementCount === 0;
    otherList.hidden = otherList.childElementCount === 0;

    await loadReadings(devicesResponse.data);
}

// One row: icon, name and status
function createDeviceRow(device) {
    const row = document.createElement("li");
    const icon = document.createElement("img");
    const name = document.createElement("span");

    row.className = "overview-device-row";
    icon.className = "overview-device-icon";
    name.className = "overview-device-name";

    icon.src = ICONS[device.deviceId.slice(0, 4)] ?? ICONS["BUTN"];
    icon.alt = ""; // The name next to the icon already says what it is
    name.textContent = device.name; // textContent, so the name is never run as HTML

    row.appendChild(icon);
    row.appendChild(name);
    row.appendChild(deviceStatus(device)); // WEB-2.4

    return row;
}

// WEB-2.4: the status to the right in the row. Buttons and displays have no status
function deviceStatus(device) {
    const type = device.deviceId.slice(0, 4);

    if (type !== "LGHT" && type !== "TEMP") {
        return document.createElement("span");
    }
    return createStatus(device.deviceId, device.value);
}

// Makes the text for one value: Tændt, Slukket, Trykket, Sluppet or 21,5 °C
function createStatus(deviceId, value) {
    const status = document.createElement("span");
    const type = deviceId.slice(0, 4);
    const on = value === 1;

    if (value == null) { // True for both null and undefined
        status.className = "device-status status-off";
        status.textContent = "Ingen data";
    } else if (type === "LGHT") {
        status.className = on ? "device-status status-on" : "device-status status-off";
        status.textContent = on ? "Tændt" : "Slukket";
    } else if (type === "BUTN") {
        status.className = "device-status status-value";
        status.textContent = on ? "Trykket" : "Sluppet";
    } else if (type === "TEMP") {
        status.className = "device-status status-value";
        status.textContent = value.toFixed(1).replace(".", ",") + " °C";
    } else {
        status.className = "device-status status-value";
        status.textContent = value;
    }
    return status;
}

// Shows the newest readings, newest first. devices is used to show names instead of ids
async function loadReadings(devices) {
    const list = document.getElementById("readings-list");
    const message = document.getElementById("readings-message");

    list.textContent = "";
    message.textContent = "";

    // GET /api/readings. The server sends the newest first
    const response = await callApi("GET", "/api/readings?limit=10");

    if (!response.ok) {
        message.textContent = "Kunne ikke hente målingerne. Prøv igen.";
        return;
    }
    if (response.data.length === 0) {
        message.textContent = "Ingen målinger endnu";
        return;
    }

    for (const reading of response.data) {
        const device = devices.find(d => d.deviceId === reading.deviceId);
        const row = document.createElement("li");
        const time = document.createElement("span");
        const name = document.createElement("span");

        row.className = "reading-row";
        time.className = "reading-time";
        time.textContent = formatTime(reading.timestamp);
        name.textContent = device ? device.name : reading.deviceId;

        row.appendChild(time);
        row.appendChild(name);
        row.appendChild(createStatus(reading.deviceId, reading.value));
        list.appendChild(row);
    }
}

// "2026-12-08T21:16:30" -> "8. dec., 21.16.30"
function formatTime(timestamp) {
    return new Date(timestamp).toLocaleString("da-DK", {
        day: "numeric", month: "short", hour: "2-digit", minute: "2-digit", second: "2-digit"
    });
}

// "Opdater": gets the devices and readings again
async function refreshOverview() {
    const button = document.getElementById("refresh-button");
    button.disabled = true; // So the user cannot start two updates at the same time
    await loadOverview();
    button.disabled = false;
}
