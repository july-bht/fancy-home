// Shows that the JavaScript file was loaded
console.log("The JavaScript file was loaded.");


// WEB-1: log in, keep the token, and show the overview.

// ---------- Show the right page ----------

// Shows the login page and hides the overview (WEB-1.1)
function showLogin() {
    document.getElementById("login-view").hidden = false;
    document.getElementById("overview-view").hidden = true;
    document.getElementById("username").focus();
}

// Shows the overview with the name of the home (WEB-1.2)
function showOverview(homeName) {
    document.getElementById("home-name").textContent = homeName;
    document.getElementById("login-view").hidden = true;
    document.getElementById("overview-view").hidden = false;
}

// Shows a message under the login form (WEB-1.3). "" removes it.
function showLoginError(message) {
    document.getElementById("login-error").textContent = message;
}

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

// ---------- Load the page ----------

// When the page is loaded, set up the event listener for the login form
document.getElementById("login-form").addEventListener("submit", login);

// Check if the user is already logged in by looking for a token in sessionStorage
// sessionStorage is emptied when the tab is closed.
if (sessionStorage.getItem("token")) {
    showOverview(sessionStorage.getItem("homeName"));
} else {
    showLogin();
}