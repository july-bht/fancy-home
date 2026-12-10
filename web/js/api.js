// This file contains the JavaScript functions for the API calls (WEB-1.2, WEB-1.3, WEB-3.2, WEB-3.3).

// Log in
async function login(event) {

    // Stop the browser from reloading the page, which is what a form does by default
    event.preventDefault();

    const username = document.getElementById("username").value; 
    const passwordField = document.getElementById("password"); 
    const button = document.getElementById("login-button"); 

    showLoginError(""); // Clear any previous error message
    button.disabled = true;  // So the user cannot send the same login twice

    // Axios
    try {
            const response = await axios.post("/api/login", {
            username: username,
            password: passwordField.value
        });
         const data = response.data; // { token: "...", home: { name: "..." } }

        // Save the token and home name in sessionStorage, which is cleared when the tab is closed
        sessionStorage.setItem("token", data.token);
        sessionStorage.setItem("homeName", data.home.name);
        passwordField.value = ""; // Clear the password field for security reasons

        // Show the overview page with the name of the home
        showOverview(data.home.name);
        
    } catch (error) {
        // Axios throws for every status that is not 2xx, and when the server cannot be reached
        if (!error.response) {
            // No answer at all: the server is not running, or the address is wrong
            showLoginError("Kan ikke få forbindelse til serveren");
        } else if (error.response.status === 401) {
            // 401: wrong username or password. Stay on the login page (WEB-1.3)
            showLoginError("Forkert brugernavn eller kodeord");
            passwordField.value = ""; // Clear the password field
            passwordField.focus(); // Focus the password field so the user can try again
        } else if (error.response.status === 400) {
            showLoginError("Udfyld både brugernavn og kodeord");
        } else {
            showLoginError("Noget gik galt. Prøv igen.");
        }
    } finally {
        button.disabled = false;
    }
}

// API calls for login tokens

// Sends a request to the API with the token (API-1.2, API-3.2)
async function callApi(method, url, body) {

    try {
        // One Axios call for GET, POST, PUT and DELETE.
        const response = await axios({
            method: method,
            url: url,
            data: body,
            headers: { "Authorization": "Bearer " + sessionStorage.getItem("token") }
        });
        return { ok: true, status: response.status, data: response.data };

    } catch (error) {
        if (!error.response) {
            return { ok: false, status: 0, data: { error: "Kan ikke få forbindelse til serveren" } };
        }
        if (error.response.status === 401) {
            forgetLogin(); // The token is no longer valid
        }
        return { ok: false, status: error.response.status, data: error.response.data };
    }
}

// Log out 
async function logout() {
    await callApi("POST", "/api/logout");
    forgetLogin();
}