// This file contains the JavaScript code for the dashboard page, which displays the status of all inputs and outputs in the system.

// The first 4 letters say what kind of device it is: BUTN, TEMP, LGHT, DISP
const ICONS = {
    "BUTN": "/icons/button.svg",
    "TEMP": "/icons/sensor.svg",
    "LGHT": "/icons/light.svg",
    "DISP": "/icons/screen.svg"
};

async function loadOverview() {
    const inputList = document.getElementById("overview-input-list");
    const outputList = document.getElementById("overview-output-list");

    // Clear the lists before loading new data
    inputList.textContent = "";
    outputList.textContent = "";

    // GET /api/devices 
    const devicesResponse = await callApi("GET", "/api/devices");
    if (!devicesResponse.ok) {
        document.getElementById("overview-message").textContent = "Kunne ikke hente enhederne. Prøv igen.";
        return;
    }

    for (const device of devicesResponse.data) {
        // The icon comes from the first 4 letters of the id: BUTN, TEMP, LGHT, DISP
        const icon = ICONS[device.deviceId.slice(0, 4)] ?? ICONS["BUTN"];

        // Add the device to the right list based on its type
        if (device.type === "input") {
            inputList.appendChild(createDeviceRow(device, icon));
        } else if (device.type === "output") {
            outputList.appendChild(createDeviceRow(device, icon));
        }
    }

    // tell user if the list is empty
    if (inputList.childElementCount === 0) {
        inputList.appendChild(createEmptyRow("Ingen inputs fundet"));
    }
    if (outputList.childElementCount === 0) {
        outputList.appendChild(createEmptyRow("Ingen outputs fundet"));
    }

    // tell user if the list is empty
    if (inputList.childElementCount === 0) {
        inputList.appendChild(createEmptyRow("Ingen inputs fundet"));
    }
    if (outputList.childElementCount === 0) {
        outputList.appendChild(createEmptyRow("Ingen outputs fundet"));
    }

    // Load the readings after the devices, so we can show the names instead of ids
    await loadReadings(devicesResponse.data);
}

// Shows the newest readings from the home, newest first.
// devices is the list from /api/devices. It is used to show names instead of ids.
async function loadReadings(devices) {
    const table = document.getElementById("readings-table");
    const list = document.getElementById("readings-list");
    const message = document.getElementById("readings-message");

    // GET /api/readings. The server sends the newest first
    const response = await callApi("GET", "/api/readings?limit=10");

    list.textContent = "";
    message.textContent = "";
    table.hidden = true;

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
        const row = document.createElement("tr");

        row.insertCell().textContent = formatTime(reading.timestamp);
        row.insertCell().textContent = device ? device.name : reading.deviceId;
        row.insertCell().appendChild(createStatus(reading.deviceId, reading.value));

        list.appendChild(row);
    }
    table.hidden = false;
}

// "2026-12-08T21:16:30" -> "8. dec., 21.16.30"
function formatTime(timestamp) {
    return new Date(timestamp).toLocaleString("da-DK", {
        day: "numeric", month: "short", hour: "2-digit", minute: "2-digit", second: "2-digit"
    });
}

function createDeviceRow(device, iconUrl) {
    const row = document.createElement("li");
    const icon = document.createElement("img");
    const name = document.createElement("span");

    row.className = "overview-device-row";
    icon.className = "overview-device-icon";
    name.className = "overview-device-name";

    icon.src = iconUrl;
    icon.alt = ""; // the name next to the icon already says what it is
    icon.width = 30;
    icon.height = 30;
    name.textContent = device.name;

    row.appendChild(icon);
    row.appendChild(name);
    row.appendChild(deviceStatus(device)); // WEB-2.4: Tændt, Slukket or 21.5 °C

    return row;
}

// Creates a row with a message, used when there are no devices of a certain type
function createEmptyRow(message) {
    const row = document.createElement("li");
    row.className = "overview-device-row";
    row.textContent = message;
    return row;
}

// WEB-2.4: the status to the right in the device row. Buttons and displays have no status.
function deviceStatus(device) {
    const type = device.deviceId.slice(0, 4); // BUTN, TEMP, LGHT or DISP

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

    if (value == null) { // true for both null and undefined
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