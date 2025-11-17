# WebUI C++ Example

![screenshot](README/screenshot.png)

---

# 📁 Obsah projektu (English version is below)

### Backend (`src/main.cpp`, `src/app.cpp`)
- Obsluhuje události z UI.
- Odesílá data grafu pomocí `send_raw`.
- Vrací hodnoty sliderů, přepínače a tlačítka.
- Generuje a vrací CSV data.

### Frontend (`ui/`)
- `index.html` – struktura UI.
- `index.js` – logika a komunikace s backendem.
- `index.scss` – zdrojové styly.
- `index.css` – generovaný CSS.
- Knihovny: `chart.js`, `nouislider.js`, `webui.js`.

---

# ▶️ Kompilace a spuštění

### Požadavky
- Kompilátor s podporou C++20  
- Knihovna WebUI (součást projektu)  
- `nlohmann/json` (součást projektu)

## Windows

1. Stáhni Python 3 z Microsoft Store.
2. **Volitelné:** Nainstaluj [Git](https://git-scm.com/downloads)  
   (ponech výchozí nastavení, jen potvrzuj *Next*)
3. Nainstaluj [MSYS2](https://www.msys2.org/) (MinGW)

   - Po instalaci se automaticky otevře okno **MSYS2 UCRT64**. Spusť v něm:

     ```
     pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake
     ```

     Ponech výchozí volby (Enter) a potvrď **Y**.
   - Přidej MSYS2 do systémové proměnné PATH:  
     `Ovládací panely → Systém a zabezpečení → Systém → Upřesnit nastavení systému → Proměnné prostředí`  
     Podrobnosti v odstavci 7 [zde](https://code.visualstudio.com/docs/cpp/config-mingw).

4. Nainstaluj [VS Code](https://code.visualstudio.com/download)

---

## Linux

Nainstaluj potřebné balíčky:

```
sudo apt install git code gcc cmake
```

---

## Nastavení VS Code

1. Nainstaluj rozšíření:  
`C/C++ Extension Pack, Better Syntax, CMake Language Support, Office Viewer`
2. Pro použití C++20 při code review:  
`Ctrl+, → cppstandard → změň výchozí hodnotu`

---

## Stažení, kompilace a spuštění

1. Stáhni si tento projekt:

    - Pokud máš Git, naklonuj repo přímo ve VS Code.  
    Jinak stáhni ZIP a rozbal ho.
    - Vyber pracovní složku, otevři projekt (důvěřuj autorům).  
    Nech ho automaticky nakonfigurovat (stáhne potřebné komponenty).  
    Nastav kompilátor **GCC**.

2. Po konfiguraci stiskni **F7** (Build) — kompilace by měla skončit bez chyby s kódem `0`.

3. Program spusť pomocí **Shift+F5** (Run)  
nebo otevři vzniklý spustitelný soubor ve výstupní složce.

---

# 🎨 SCSS – jak s ním pracovat ve VS Code

1. Nainstaluj rozšíření: **Live Sass Compiler (autor: Glenn Marks)**  
2. Otevři soubor:

    ```
    .vscode/settings.json
    ```

3. Přidej:

    ```json
    {
    "liveSassCompile.settings.generateMap": false
    }
    ```

    *(Liší se od výchozí hodnoty – default generuje `.css.map`.)*

4. Klikni na:

    ```
    Watch Sass
    ```

Po uložení `index.scss` se automaticky vytvoří `index.css`.

---

# 🧩 Komponenty v UI - zkrácené shrnutí

## Button
**HTML**
```html
<button id="buttonTestId" onclick="buttonTestF()">Button</button>
```
**JS**
```javascript
async function buttonTestF() {
    const response = await webui.buttonTestB();
    if (Boolean(Number(response))) {
        console.info("buttonTestId was clicked.");
    }
};
```
**cpp**
```cpp
void App::buttonTestB(webui_oop::Event &e)
{
    std::cout << "buttonTestId was clicked." << std::endl;
    e.return_bool(true);
}
```

---

## Switch
**HTML**
```html
<label class="switch">
  <input type="checkbox" id="checkboxTestId" onchange="checkboxTestF()">
  <span class="slider-round"></span>
</label>
```
**JS**
```javascript
async function checkboxTestF() {
    const checkboxTest = document.getElementById("checkboxTestId");

    const response = await webui.checkboxTestB(checkboxTest.checked);
    responseBool = Boolean(Number(response));
    checkboxTest.checked = responseBool;
    console.info("checkboxTestId: ", responseBool);
};
```
**cpp**
```cpp
void App::checkboxTestB(webui_oop::Event &e)
{
    int value = e.get_bool();
    std::cout << "checkboxTestId: " << value << std::endl;
    e.return_bool(value);
}
```

---

## Slider
**HTML**
```html
<input type="range" id="sliderTestId" min="0" max="100" value="50" oninput="sliderTestValueF()">
<span id="sliderTestValueId">50</span>
```
**JS**
```javascript
async function sliderTestValueF() {
    const slider = document.getElementById("sliderTestId");
    const sliderValue = document.getElementById("sliderTestValueId");

    const value = parseInt(slider.value);
    const response = await webui.sliderTestB(value);
    sliderValue.textContent = response;
};
```
**cpp**
```cpp
void App::sliderTestB(webui_oop::Event &e)
{
    int value = e.get_int();
    std::cout << "sliderTestId: " << value << std::endl;
    e.return_int(value);
}
```

---

## Slider Double
**HTML**
```html
<div id="sliderDoubleTestId"></div>
<span id="sliderDoubleTestValueId">300 - 800</span>
```
**JS**
```javascript
sliderDoubleTest.noUiSlider.on('update', async function (values) {
    if (typeof webui === "undefined") return;

    const response = await webui.sliderDoubleTestB(values[0], values[1]);
    const [responseMin, responseMax] = response.split(';').map(Number);
    sliderDoubleTestValue.textContent = `${responseMin} - ${responseMax}`;
});
```
**cpp**
```cpp
void App::sliderDoubleTestB(webui_oop::Event &e)
{
    int min = e.get_int(0);
    int max = e.get_int(1);
    std::cout << "sliderDoubleTestId: " << min << " - " << max << std::endl;
    std::string value = std::to_string(min) + ";" + std::to_string(max);
    e.return_string(value);
}
```

---

## Chart
**HTML**
```html
<canvas id="chartTestId"></canvas>
```
**JS**
```javascript
function chartTestUpdate(rawData) {
    const text = new TextDecoder().decode(rawData);
    const obj = JSON.parse(text);
    chartTest.data.labels = obj.Xvalues;
    chartTest.data.datasets[0].data = obj.Yvalues;
    chartTest.update("none");
};
```
**cpp**
```cpp
def __sendDataLoop(self):
    ...
    window_.send_raw("chartTestUpdate", raw.data(), raw.size());
```

---

## Save CSV
**HTML**
```html
<button id="buttonSaveCsvId" onclick="buttonSaveCsvF()">Save to CSV</button>
```
**JS**
```javascript
async function buttonSaveCsvF() {
    const csv = await webui.buttonSaveCsvB();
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
};
```
**cpp**
```cpp
def __buttonSaveCsvB(self, e):
    ...
    e.return_string(csv);
    std::cout << "buttonSaveCsvB was clicked. Data were saved to CSV." << std::endl;
```

---

# 🇬🇧 English Version

### Backend (`src/main.cpp`, `src/app.cpp`)
- Handles UI events via `webui_oop::bind`.
- Sends chart data using event return values (`buttonTestChartB`).
- Returns values of sliders, checkbox, and button (confirmed in `app.cpp` methods).
- Generates and returns CSV data (`buttonSaveCsvB`).

### Frontend (`ui/`)
- `index.html` – UI structure.
- `index.js` – WebUI communication.
- `index.css` / `index.scss` – styling.
- `include/chart.js` – chart rendering.
- `include/nouislider.min.js` / `.css` – slider widgets.

---

# ▶️ Compilation and run

### Requirements
- A C++20‑capable compiler  
- WebUI library (included)  
- `nlohmann/json` (included)

## Windows

1. Download Python 3 from Microsoft Store.
2. **Optional:** Install [Git](https://git-scm.com/downloads)  
   (use default settings, just keep clicking *Next*)
3. Install [MSYS2](https://www.msys2.org/) (MinGW)

   - After installation it will open the **MSYS2 UCRT64** shell. Run:

     ```
     pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake
     ```

     Accept defaults (press Enter), then confirm with **Y**.
   - Add MSYS2 to system PATH:  
     `Control Panel → System and Security → System → Advanced system settings → Environment Variables`  
     See instructions in paragraph 7 [here](https://code.visualstudio.com/docs/cpp/config-mingw).

4. Install [VS Code](https://code.visualstudio.com/download)

---

## Linux

Install required packages:

```
apt install python3 git code gcc cmake
```

---

## VS Code Setup

1. Install extensions:  
`C/C++ Extension Pack, Better Syntax, CMake Language Support, Office Viewer`
2. To enable C++20 during code review:  
`Ctrl+, → cppstandard → adjust default setting`

---

## Download, Compile, Run

1. Download this project:

    - If you have Git installed, clone the repo directly in VS Code.  
    Otherwise download the ZIP and extract it.
    - Choose a working directory, open the project (trust authors).  
    Let it auto-configure (it will pull required components).  
    Select **GCC** as the compiler.

2. After configuration, press **F7** (Build) — it should compile without error with exit code `0`.

3. Run the program with **Shift+F5** (Run)  
or execute the built binary from the output folder.

---

# 🎨 SCSS – How to use it in VS Code

1. Install VS Code extension:  
   **Live Sass Compiler (by Glenn Marks)**  
2. Edit:

    ```
    .vscode/settings.json
    ```

3. Add:

    ```json
    {
    "liveSassCompile.settings.generateMap": false
    }
    ```

    *(This differs from default – default produces `.css.map`.)*

4. Click:

    ```
    Watch Sass
    ```

On every save of `index.scss`, the file `index.css` updates automatically.

---

# 🧩 UI Components - shortened summary

## Button
**HTML**
```html
<button id="buttonTestId" onclick="buttonTestF()">Button</button>
```
**JS**
```javascript
async function buttonTestF() {
    const response = await webui.buttonTestB();
    if (Boolean(Number(response))) {
        console.info("buttonTestId was clicked.");
    }
};
```
**cpp**
```cpp
void App::buttonTestB(webui_oop::Event &e)
{
    std::cout << "buttonTestId was clicked." << std::endl;
    e.return_bool(true);
}
```

---

## Switch
**HTML**
```html
<label class="switch">
  <input type="checkbox" id="checkboxTestId" onchange="checkboxTestF()">
  <span class="slider-round"></span>
</label>
```
**JS**
```javascript
async function checkboxTestF() {
    const checkboxTest = document.getElementById("checkboxTestId");

    const response = await webui.checkboxTestB(checkboxTest.checked);
    responseBool = Boolean(Number(response));
    checkboxTest.checked = responseBool;
    console.info("checkboxTestId: ", responseBool);
};
```
**cpp**
```cpp
void App::checkboxTestB(webui_oop::Event &e)
{
    int value = e.get_bool();
    std::cout << "checkboxTestId: " << value << std::endl;
    e.return_bool(value);
}
```

---

## Slider
**HTML**
```html
<input type="range" id="sliderTestId" min="0" max="100" value="50" oninput="sliderTestValueF()">
<span id="sliderTestValueId">50</span>
```
**JS**
```javascript
async function sliderTestValueF() {
    const slider = document.getElementById("sliderTestId");
    const sliderValue = document.getElementById("sliderTestValueId");

    const value = parseInt(slider.value);
    const response = await webui.sliderTestB(value);
    sliderValue.textContent = response;
};
```
**cpp**
```cpp
void App::sliderTestB(webui_oop::Event &e)
{
    int value = e.get_int();
    std::cout << "sliderTestId: " << value << std::endl;
    e.return_int(value);
}
```

---

## Slider Double
**HTML**
```html
<div id="sliderDoubleTestId"></div>
<span id="sliderDoubleTestValueId">300 - 800</span>
```
**JS**
```javascript
sliderDoubleTest.noUiSlider.on('update', async function (values) {
    if (typeof webui === "undefined") return;

    const response = await webui.sliderDoubleTestB(values[0], values[1]);
    const [responseMin, responseMax] = response.split(';').map(Number);
    sliderDoubleTestValue.textContent = `${responseMin} - ${responseMax}`;
});
```
**cpp**
```cpp
void App::sliderDoubleTestB(webui_oop::Event &e)
{
    int min = e.get_int(0);
    int max = e.get_int(1);
    std::cout << "sliderDoubleTestId: " << min << " - " << max << std::endl;
    std::string value = std::to_string(min) + ";" + std::to_string(max);
    e.return_string(value);
}
```

---

## Chart
**HTML**
```html
<canvas id="chartTestId"></canvas>
```
**JS**
```javascript
function chartTestUpdate(rawData) {
    const text = new TextDecoder().decode(rawData);
    const obj = JSON.parse(text);
    chartTest.data.labels = obj.Xvalues;
    chartTest.data.datasets[0].data = obj.Yvalues;
    chartTest.update("none");
};
```
**cpp**
```cpp
void App::sendDataLoop(std::stop_token stopToken)
{
    ...
    window_.send_raw("chartTestUpdate", raw.data(), raw.size());
}
```

---

## Save CSV
**HTML**
```html
<button id="buttonSaveCsvId" onclick="buttonSaveCsvF()">Save to CSV</button>
```
**JS**
```javascript
async function buttonSaveCsvF() {
    const csv = await webui.buttonSaveCsvB();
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
};
```
**cpp**
```cpp
void App::buttonSaveCsvB(webui_oop::Event &e)
{
    ...
    e.return_string(csv);
    std::cout << "buttonSaveCsvB was clicked. Data were saved to CSV." << std::endl;
}
```