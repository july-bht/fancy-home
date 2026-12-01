// This file contains the JavaScript functions for the API calls (WEB-1.2, WEB-1.3, WEB-3.2, WEB-3.3).
// ----------------------------------------------------------------

// ---------- Log in ----------

// Runs when the user presses "Log ind" or Enter in the form
async function login(event) {

    // Stop the browser from reloading the page, which is what a form does by default
    event.preventDefault();

    const username = document.getElementById("username").value; // value of the username field
    const passwordField = document.getElementById("password"); // the password field itself, not its value, so we can clear it later
    const button = document.getElementById("login-button"); // the login button, so we can disable it while waiting for the server

    showLoginError(""); // Clear any previous error message
    button.disabled = true;  // So the user cannot send the same login twice

    try {
        // POST /api/login (API-3.1). fetch() is used directly here, not callApi(), 
        // because 401 means "wrong password" on this page, not "logged out".
        const response = await fetch("/api/login", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({ username: username, password: passwordField.value })
        });
        if (response.ok) { // if the response status is 200, the login was successful
            // then save the token for the other API calls, and show the overview (WEB-1.2)
            const data = await response.json(); // { token: "...", home: { name: "..." } }

            // Save the token and home name in sessionStorage, which is cleared when the tab is closed
            sessionStorage.setItem("token", data.token);
            sessionStorage.setItem("homeName", data.home.name);
            passwordField.value = ""; // Clear the password field for security reasons

            // Show the overview page with the name of the home
            showOverview(data.home.name);

        } else if (response.status === 401) {
            // 401: wrong username or password. Stay on the login page (WEB-1.3)
            showLoginError("Forkert brugernavn eller kodeord");
            passwordField.value = ""; // Clear the password field 
            passwordField.focus(); // Focus the password field so the user can try again
        } else if (response.status === 400) {
            showLoginError("Udfyld både brugernavn og kodeord");
        } else {
            showLoginError("Noget gik galt. Prøv igen.");
        }
    } catch (error) {
        // fetch() throws if the server cannot be reached at all
        showLoginError("Kan ikke få forbindelse til serveren");
    } finally {
        button.disabled = false;
    }
}

// ---------- API calls for login tokens ----------

// Sends a request to the API with the token (API-1.2, API-3.2)
async function callApi(method, url, body) {

    // The token is stored in sessionStorage, which is cleared when the tab is closed.
    const options = {
        method: method,
        headers: {
            "Content-Type": "application/json",
            "Authorization": "Bearer " + sessionStorage.getItem("token")
        }
    };
    // If there is a body, add it to the request. It will be converted to JSON.
    if (body !== undefined) {
        options.body = JSON.stringify(body);
    }

    // Send the request to the server and wait for the response
    try {
        const response = await fetch(url, options);
        const data = await response.json().catch(() => null);  // null if there is no JSON

        // If the server says 401, the token is no longer valid
        if (response.status === 401) {
            forgetLogin();
        }
        // Return the response status and data to the caller
        return { ok: response.ok, status: response.status, data: data }; // { ok, status, data }

    // The server cannot be reached at all
    } catch (error) {
        return { ok: false, status: 0, data: { error: "Kan ikke få forbindelse til serveren" } };
    }
}

// ---------- Log out ----------

// Tells the server to forget the token (API-3.3), then shows the login page.
async function logout() {

    // Tell the server to forget the token, but do not wait for the response
    await callApi("POST", "/api/logout");

    // Show the login page and forget the token in the browser (WEB-1.3)
    forgetLogin();
}