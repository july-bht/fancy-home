// This file contains the JavaScript functions for the dialogs shown in the application (WEB-3).
// ----------------------------------------------------------------


// Closes a <dialog> if it is open
function closeDialog(id) {
    const dialog = document.getElementById(id);
    if (dialog.open) {
        dialog.close();
    }
}


// ---------- Confirm buttons ----------
const cancelBtn = document.getElementById('confirm-no');
const confirmBtn = document.getElementById('confirm-yes');

// If "annuller" is clicked the dialog will close
if (cancelBtn) {
    cancelBtn.addEventListener('click', () => {
        closeDialog('confirm-dialog');
    });
}

// Toast function - TEST
let toastTimer = null;

function toast() {
    const x = document.getElementById('confirm-toast');

    x.classList.remove('hidden');

    x.classList.add("flex");

    // setTimeout(function () { x.classList.remove("flex"); }, 3000);
    
    toastTimer = setTimeout(hideToast, 3000);

}

function hideToast() {
    const x = document.getElementById('confirm-toast');
    x.classList.add('hidden');
    x.classList.remove("flex");
}

