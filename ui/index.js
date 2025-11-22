/* ---------------------------------
   Button
--------------------------------- */
async function buttonTestF() {
    const response = await webui.buttonTestB();
    if (Boolean(Number(response))) {
        console.info("buttonTestId was clicked.");
    }
};

/* ---------------------------------
   Switch
--------------------------------- */
async function checkboxTestF() {
    const checkboxTest = document.getElementById("checkboxTestId");

    const response = await webui.checkboxTestB(checkboxTest.checked);
    responseBool = Boolean(Number(response));
    checkboxTest.checked = responseBool;
    console.info("checkboxTestId: ", responseBool);
};

/* ---------------------------------
   Slider
--------------------------------- */
async function sliderTestValueF() {
    const slider = document.getElementById("sliderTestId");
    const sliderValue = document.getElementById("sliderTestValueId");

    const value = parseInt(slider.value);
    const response = await webui.sliderTestB(value);
    sliderValue.textContent = response;
};

/* ---------------------------------
   Slider Double
--------------------------------- */
const sliderDoubleTest = document.getElementById("sliderDoubleTestId");
const sliderDoubleTestValue = document.getElementById("sliderDoubleTestValueId");

noUiSlider.create(sliderDoubleTest, {
    start: [300, 800],
    connect: true,
    step: 10,
    margin: 10,
    range: {
        min: 190,
        max: 1100
    }
});

sliderDoubleTest.noUiSlider.on("update", async function (values) {
    // Skip the handler if the global "webui" object isn't initialized yet. Only for non-DOM objects.
    if (typeof webui === "undefined") return;

    const response = await webui.sliderDoubleTestB(values[0], values[1]);
    const [responseMin, responseMax] = response.split(";").map(Number);
    sliderDoubleTestValue.textContent = `${responseMin} - ${responseMax}`;
});

/* ---------------------------------
   Chart
--------------------------------- */
const ctx = document.getElementById("chartTestId").getContext("2d");
const chartTest = new Chart(ctx, {
    type: "line",
    data: {
        labels: [],
        datasets: [
            {
                label: "Data",
                borderColor: "blue",
                data: [],
                fill: false,
                pointRadius: 0
            }
        ]
    },
    options: {
        scales: {
            x: { title: { display: true, text: "X-values" } },
            y: {
                title: { display: true, text: "Y-values" },
                beginAtZero: true
            }
        }
    }
});

function chartTestUpdate(rawData) {
    //console.log("rawData: ", rawData)
    const text = new TextDecoder().decode(rawData);
    const obj = JSON.parse(text);
    //console.log(obj)
    chartTest.data.labels = obj.Xvalues;
    chartTest.data.datasets[0].data = obj.Yvalues;
    chartTest.update("none");
};

/* ---------------------------------
   Button Save CSV
--------------------------------- */
async function buttonSaveCsvF() {
    const csv = await webui.buttonSaveCsvB();
    console.log(csv)
    if ("showSaveFilePicker" in window) {
        try {
            const handle = await window.showSaveFilePicker({
                suggestedName: "data.csv",
                types: [{
                    description: "CSV file",
                    accept: { "text/csv": [".csv"] },
                }],
            });
            const writable = await handle.createWritable();
            await writable.write(csv);
            await writable.close();
        } catch (err) {
            console.log("Save canceled or failed:", err);
        }
    } else {
        // fallback to classic download
        const blob = new Blob([csv], { type: "text/csv" });
        const link = document.createElement("a");
        link.href = URL.createObjectURL(blob);
        link.download = "data.csv";
        link.click();
    }
};

/* ---------------------------------
   Test Connection
--------------------------------- */
document.addEventListener("DOMContentLoaded", function () {
    // DOM is loaded. Check if `webui` object is available
    if (typeof webui !== "undefined") {
        // Set events callback
        webui.setEventCallback((e) => {
            if (e == webui.event.CONNECTED) {
                // Connection to the backend is established
                console.log("Connected.");
            } else if (e == webui.event.DISCONNECTED) {
                // Connection to the backend is lost
                console.log("Disconnected.");
            }
        });
    } else {
        // The virtual file webui.js is not included
        alert("Could not load webui.js. Only one connection is allowed for server mode.");
    }
});