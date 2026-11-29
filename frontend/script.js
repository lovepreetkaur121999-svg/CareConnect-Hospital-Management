// CareConnect Hospital Management System

async function displayPatients() {

    try {
        let response = await fetch("/patients");

        if (!response.ok) {
            throw new Error("Unable to load records");
        }

        let data = await response.text();

        let table = document.getElementById("patientTable");

        table.innerHTML = "";

        let records = data.trim() === ""
            ? []
            : data.trim().split("\n");

        records.forEach(function(record) {

            let patient = record.split("|");

            let row = table.insertRow();

            row.insertCell(0).innerText = patient[0];
            row.insertCell(1).innerText = patient[1];
            row.insertCell(2).innerText = patient[2];

        });

        document.getElementById("patientCount").innerText =
            records.length;

    } catch (error) {
        alert("Unable to connect to C++ backend.");
    }
}

async function addPatient() {

    let name = prompt("Enter Patient Name:");

    if (!name || !name.trim()) return;

    let department = prompt("Enter Department:");

    if (!department || !department.trim()) return;

    try {
        let response = await fetch("/addPatient", {
            method: "POST",
            headers: {
                "Content-Type": "text/plain"
            },
            body: name.trim() + "|" + department.trim()
        });

        if (!response.ok) {
            throw new Error("Unable to save patient");
        }

        alert("Patient Saved Successfully!");

        await displayPatients();

    } catch (error) {
        alert("Patient could not be saved.");
    }
}

document.addEventListener("DOMContentLoaded", displayPatients);

async function displayDoctors() {

    try {
        let response = await fetch("/doctors");

        if (!response.ok)
            throw new Error("Unable to load doctors");

        let data = await response.text();

        let table = document.getElementById("doctorTable");

        table.innerHTML = "";

        let records = data.trim() === ""
            ? []
            : data.trim().split("\n");

        records.forEach(function(record) {

            let doctor = record.split("|");

            let row = table.insertRow();

            row.insertCell(0).innerText = doctor[0];
            row.insertCell(1).innerText = doctor[1];
            row.insertCell(2).innerText = doctor[2];

        });

    } catch (error) {
        alert("Unable to load doctor records.");
    }
}

async function addDoctor() {

    let name = prompt("Enter Doctor Name:");

    if (!name || !name.trim()) return;

    let specialization = prompt("Enter Specialization:");

    if (!specialization || !specialization.trim()) return;

    try {
        let response = await fetch("/addDoctor", {

            method: "POST",

            headers: {
                "Content-Type": "text/plain"
            },

            body: name.trim() + "|" + specialization.trim()

        });

        if (!response.ok)
            throw new Error("Unable to save doctor");

        alert("Doctor Registered Successfully!");

        await displayDoctors();

    } catch (error) {
        alert("Doctor could not be saved.");
    }
}

document.addEventListener("DOMContentLoaded", displayDoctors);

async function displayAppointments() {

    try {
        let response = await fetch("/appointments");

        if (!response.ok)
            throw new Error("Loading failed");

        let data = await response.text();

        let table = document.getElementById("appointmentTable");

        table.innerHTML = "";

        let records = data.trim() === ""
            ? []
            : data.trim().split("\n");

        records.forEach(function(record) {

            let appointment = record.split("|");

            let row = table.insertRow();

            appointment.forEach(function(value) {
                row.insertCell().innerText = value;
            });

        });

    } catch (error) {
        alert("Unable to load appointments.");
    }
}

async function addAppointment() {

    let patient = document.getElementById("appointmentPatient").value.trim();

    let doctor = document.getElementById("appointmentDoctor").value.trim();

    let date = document.getElementById("appointmentDate").value;

    let time = document.getElementById("appointmentTime").value;

    if (!patient || !doctor || !date || !time) {

        alert("Please fill all appointment details.");
        return;
    }

    if (patient.includes("|") || doctor.includes("|")) {
        alert("Invalid name.");
        return;
    }

    try {
        let response = await fetch("/addAppointment", {

            method: "POST",

            headers: {
                "Content-Type": "text/plain"
            },

            body: patient + "|" + doctor + "|" + date + "|" + time

        });

        if (!response.ok)
            throw new Error("Booking failed");

        alert("Appointment Booked Successfully!");

        await displayAppointments();

    } catch (error) {
        alert("Unable to book appointment.");
    }
}

document.addEventListener("DOMContentLoaded", displayAppointments);

async function displayBills() {

    try {
        let response = await fetch("/bills");

        if (!response.ok)
            throw new Error("Loading failed");

        let data = await response.text();

        let table = document.getElementById("billTable");

        table.innerHTML = "";

        let records = data.trim() === ""
            ? []
            : data.trim().split("\n");

        records.forEach(function(record) {

            let bill = record.split("|");

            let row = table.insertRow();

            bill.forEach(function(value, index) {

                row.insertCell().innerText =
                    index >= 2
                    ? "Rs. " + Number(value).toFixed(2)
                    : value;

            });

        });

    } catch (error) {
        alert("Unable to load bills.");
    }
}

async function addBill() {

    let patient = document.getElementById("billPatient").value.trim();

    let consultation = document.getElementById("consultationFee").value;

    let tests = document.getElementById("testCharges").value;

    let medicines = document.getElementById("medicineCharges").value;

    if (!patient || consultation === "" ||
        tests === "" || medicines === "") {

        alert("Please fill all billing details.");
        return;
    }

    if (patient.includes("|") ||
        Number(consultation) < 0 ||
        Number(tests) < 0 ||
        Number(medicines) < 0) {

        alert("Invalid billing details.");
        return;
    }

    try {

        let response = await fetch("/addBill", {

            method: "POST",

            headers: {
                "Content-Type": "text/plain"
            },

            body: patient + "|" + consultation +
                  "|" + tests + "|" + medicines

        });

        if (!response.ok)
            throw new Error("Billing failed");

        alert("Bill Generated Successfully!");

        await displayBills();

    } catch (error) {
        alert("Unable to generate bill.");
    }
}

document.addEventListener("DOMContentLoaded", displayBills);

async function displayMedicalRecords() {

    try {

        let response = await fetch("/medicalRecords");

        if (!response.ok)
            throw new Error("Loading failed");

        let data = await response.text();

        let table = document.getElementById("medicalRecordTable");

        table.innerHTML = "";

        let records = data.trim() === ""
            ? []
            : data.trim().split("\n");

        records.forEach(function(record) {

            let fields = record.split("|");

            let row = table.insertRow();

            fields.forEach(function(value) {
                row.insertCell().innerText = value;
            });

        });

    } catch (error) {
        alert("Unable to load medical records.");
    }
}

async function addMedicalRecord() {

    let patient = document.getElementById("recordPatient").value.trim();

    let diagnosis = document.getElementById("recordDiagnosis").value.trim();

    let treatment = document.getElementById("recordTreatment").value.trim();

    let medicines = document.getElementById("recordMedicines").value.trim();

    let fields = [patient, diagnosis, treatment, medicines];

    if (fields.some(value => value === "")) {

        alert("Please fill all medical details.");
        return;
    }

    if (fields.some(value => value.includes("|"))) {

        alert("Invalid medical details.");
        return;
    }

    try {

        let response = await fetch("/addMedicalRecord", {

            method: "POST",

            headers: {
                "Content-Type": "text/plain"
            },

            body: fields.join("|")

        });

        if (!response.ok)
            throw new Error("Saving failed");

        alert("Medical Record Saved Successfully!");

        await displayMedicalRecords();

    } catch (error) {
        alert("Unable to save medical record.");
    }
}

document.addEventListener("DOMContentLoaded", displayMedicalRecords);

async function downloadReport(type) {

    const headers = {

        patients: [
            "Patient ID", "Patient Name", "Department"
        ],

        doctors: [
            "Doctor ID", "Doctor Name", "Specialization"
        ],

        appointments: [
            "Appointment ID", "Patient Name",
            "Doctor Name", "Date", "Time"
        ],

        bills: [
            "Bill ID", "Patient Name", "Consultation",
            "Tests", "Medicines", "Total Amount"
        ],

        medicalRecords: [
            "Record ID", "Patient Name", "Diagnosis",
            "Treatment", "Medicines"
        ]
    };

    try {

        let response = await fetch("/" + type);

        if (!response.ok)
            throw new Error("Download failed");

        let data = await response.text();

        if (!data.trim()) {
            alert("No records available.");
            return;
        }

        function csvCell(value) {

            value = String(value);

            if (/^\s*[=+\-@]/.test(value))
                value = "'" + value;

            return '"' + value.replace(/"/g, '""') + '"';
        }

        let csv = headers[type].map(csvCell).join(",") + "\r\n";

        data.trim().split("\n").forEach(function(line) {

            csv += line.replace(/\r$/, "")
                       .split("|")
                       .map(csvCell)
                       .join(",") + "\r\n";

        });

        let blob = new Blob(["\uFEFF" + csv], {
            type: "text/csv;charset=utf-8;"
        });

        let url = URL.createObjectURL(blob);

        let link = document.createElement("a");

        link.href = url;

        link.download = "CareConnect_" + type + ".csv";

        document.body.appendChild(link);

        link.click();

        document.body.removeChild(link);

        setTimeout(function() {
            URL.revokeObjectURL(url);
        }, 1000);

    } catch (error) {

        alert("Unable to download report.");

    }
}

async function updateDashboard() {

    const modules = [
        ["patients", "patientCount"],
        ["doctors", "doctorCount"],
        ["appointments", "appointmentCount"]
    ];

    for (let module of modules) {

        try {

            let response = await fetch("/" + module[0]);

            if (!response.ok)
                throw new Error("Loading failed");

            let data = await response.text();

            let count = data.trim() === ""
                ? 0
                : data.trim().split("\n").length;

            let element = document.getElementById(module[1]);

            if (element)
                element.innerText = count;

        } catch (error) {

            console.log("Dashboard update failed.");

        }
    }
}

document.addEventListener("DOMContentLoaded", updateDashboard);

setInterval(updateDashboard, 3000);



