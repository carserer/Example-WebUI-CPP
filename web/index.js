const checkbox = document.getElementById("id_checkbox");

checkbox.addEventListener("change", async () => {
    const response = await webui.call("checkbox", checkbox.checked);
    checkbox.checked = Boolean(Number(response));
    console.info("Checkbox state confirmed: ", Boolean(Number(response)));
});


const slider = document.getElementById("id_slider");
const sliderValue = document.getElementById("id_slider_value");

slider.addEventListener("input", async () => {
    const val = parseInt(slider.value);
    const val_feedback = await webui.call("slider", val);
    sliderValue.textContent = val_feedback;
    console.info("Slider value: ", val_feedback)
});


const rangeOutput = document.getElementById("range_output");
const doubleSlider = document.getElementById("double_slider");

noUiSlider.create(doubleSlider, {
    start: [300, 800],
    connect: true,
    step: 10,
    margin: 10,
    range: {
        min: 190,
        max: 1100
    }
});

doubleSlider.noUiSlider.on('update', async (values) => {
    const minVal = parseInt(values[0]);
    const maxVal = parseInt(values[1]);

    const payload = `${minVal},${maxVal}`;
    const response = await webui.call("range_slider", payload);
    const [confirmedMin, confirmedMax] = response.split(',').map(Number);
    rangeOutput.textContent = `${confirmedMin} - ${confirmedMax}`;
});


const ctx = document.getElementById('concentrationChart').getContext('2d');
const chart = new Chart(ctx, {
    type: 'line',
    data: {
        labels: [],
        datasets: [
            {
                label: 'Data',
                borderColor: 'blue',
                data: [],
                fill: false,
                pointRadius: 0
            }
        ]
    },
    options: {
        scales: {
            x: { title: { display: true, text: 'X-values' } },
            y: {
                title: { display: true, text: 'Y-values' },
                beginAtZero: true
            }
        }
    }
});

function updateData(rawData) {
    console.log("rawData: ", rawData)
    const text = new TextDecoder().decode(rawData);
    const obj = JSON.parse(text);
    console.log(obj)
    chart.data.labels = obj.Xvalues;
    chart.data.datasets[0].data = obj.Yvalues;
    chart.update("none");
};

document.getElementById("id_save_csv").addEventListener("click", async () => {
    const csv = await webui.call("saveCsv");
    console.log(csv)
    if ('showSaveFilePicker' in window) {
        try {
            const handle = await window.showSaveFilePicker({
                suggestedName: "data.csv",
                types: [{
                    description: 'CSV file',
                    accept: { 'text/csv': ['.csv'] },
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
        const blob = new Blob([csv], { type: 'text/csv' });
        const link = document.createElement("a");
        link.href = URL.createObjectURL(blob);
        link.download = "data.csv";
        link.click();
    }
});