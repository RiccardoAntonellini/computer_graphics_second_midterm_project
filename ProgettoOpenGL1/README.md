# Galeone - Visita del ponte (Computer Graphics, Progetto 02)

Applicazione C++/OpenGL 3.3 core per esplorare in prima persona il ponte di un galeone,
con collisioni, due luci regolabili, shading Flat/Gouraud/Phong, Phong/Blinn-Phong,
texture 2D, cubemap e modelli OBJ.

**Autore:** Riccardo Antonellini - matricola 0001174855
**Corso:** Computer Graphics

## Requisiti software

- Windows 11, Visual Studio con workload "Sviluppo di applicazioni desktop con C++" (progetto `ProgettoOpenGL1.vcxproj`).
- Scheda grafica con supporto OpenGL 3.3 core.
- Librerie esterne:

| Libreria | Uso | Come è fornita |
|---|---|---|
| GLFW 3 | finestra, contesto OpenGL, input | `dependencies_GL_GLFW` |
| GLAD | caricamento delle funzioni OpenGL | `dependencies_GL_GLFW` |
| Dear ImGui | pannello di controllo | `dependencies_GL_GLFW/ImGui` |
| stb_image | caricamento di texture e facce della cubemap | `dependencies_GL_GLFW/include` |
| Assimp (vc142) | importazione dei modelli OBJ/MTL | `dependencies_GL_GLFW` (header e .lib); DLL nella cartella principale |
| GLM | matematica (vettori, matrici), solo header | pacchetto **NuGet** `glm` |

GLM è installato con NuGet (`Install-Package glm`). Alla prima compilazione Visual Studio ripristina
il pacchetto da solo: serve una connessione a internet, a meno che la cartella `packages` sia già
presente accanto alla soluzione.

## Compilazione ed esecuzione

1. Aprire `ProgettoOpenGL1.slnx` in Visual Studio.
2. Selezionare la configurazione `Debug` o `Release` (x64) e compilare (ripristino NuGet automatico).
3. Verificare che la **Working Directory** del progetto sia `$(ProjectDir)`
   (Proprietà progetto > Debug > Working Directory, valore predefinito). Shader, texture e modelli sono
   caricati con percorsi **relativi** (`shaders/`, `textures/`, `models/`).
4. Le DLL di Assimp, `assimp-vc142-mtd.dll` (Debug) e `assimp-vc142-mt.dll` (Release), si trovano nella
   cartella principale del progetto, accanto al file `.sln`.
5. Avviare con F5.

Se uno shader, una texture o un modello non viene trovato, il programma stampa un messaggio sulla
console: una texture o un OBJ mancante viene saltato, uno shader mancante o errato chiude
l'applicazione in modo regolare. L'applicazione non crea file `.ini`.

## Comandi

| Tasto | Azione |
|---|---|
| W A S D | avanti, sinistra, indietro, destra (Shift = corsa) |
| Mouse | orientamento della vista |
| TAB | rilascia/riprende il cursore (per cliccare il pannello) |
| F | modalità spettatore: volo libero senza collisioni |
| Spazio / Ctrl sinistro | in spettatore: sale / scende (Shift = più veloce) |
| Q / E | gira la ruota del timone |
| 1 / 2 / 3 | shading Flat / Gouraud / Phong |
| B | alterna Phong e Blinn-Phong |
| L | illuminazione on/off |
| T | texture on/off (comprese le normal map) |
| R | ripristina camera, luci, modalità di rendering e timone |
| ESC | esce dal programma |

Il pannello "Galeone - Controlli" riporta gli stessi comandi e offre: selettore di shading,
selettore del modello speculare, luce ambientale, skybox e marcatori on/off e, per ogni luce,
attivazione, **tre slider distinti X, Y, Z**, colore e intensità.

## Struttura del codice

| File | Ruolo |
|---|---|
| `Scene.h/.cpp` | `Scene`, `Object`, `Instance`, `Transform`: gerarchia e matrici mondo |
| `Geometry.h/.cpp`, `MeshData.h`, `ShapeGenerator.*` | geometrie (VAO/VBO/EBO) e primitive procedurali |
| `ObjLoader.*` | importazione OBJ/MTL con Assimp |
| `Texture2D.*`, `TextureLibrary.*` | texture 2D e cache delle texture |
| `Renderer.*`, `Shader.*` | disegno, luci, uniform |
| `Skybox.h` | cubemap e sfondo |
| `Camera.*`, `InputController.*` | camera in prima persona, input, spettatore |
| `Collision.*` | AABB, volume della camera, movimento con collisioni |
| `Galeone.*` | costruzione del ponte (una funzione per sezione) |
| `GuiLayer.*` | interfaccia ImGui |
| `shaders/objects.vert/.frag`, `skybox.vert/.frag` | shader GLSL 3.3 |

## Risorse, provenienza e licenze

| Risorsa | File | Provenienza | Licenza |
|---|---|---|---|
| Barile (OBJ) | `models/Barrel.obj` | CGTrader, "Old Barrel": https://www.cgtrader.com/free-3d-models/industrial/other/old-barrel-eca6dd6d-ce43-40e1-896a-0374041f459a | CGTrader Royalty Free License (No AI) |
| Texture del barile | `models/barrel_texture.jpg` | CGTrader, pacchetto texture gratuito di "Old Barrel" (stessa pagina del modello); `Free_barrel_color.tga` convertita in JPG | CGTrader Royalty Free License (No AI) |
| Campana (OBJ) | `models/Bell.obj` | CGTrader, "Golden Bell": https://www.cgtrader.com/free-3d-models/architectural/decoration/golden-bell-89c7c3ea-037c-442e-9868-e22bee58f496 | CGTrader Royalty Free License (No AI) |
| Skybox (6 facce PNG 1024x1024) | `textures/skybox/px,nx,py,ny,pz,nz.png` | Poly Haven, HDRI "Wasteland Clouds (Pure Sky)": https://polyhaven.com/a/wasteland_clouds_puresky | CC0 |
| Texture ponte | `textures/grey-cement.jpg` | PROVVISORIA, da sostituire con il legno scelto | DA COMPILARE |
| Texture mare | `textures/water.jpg` | Cadhatch, "Seamless Water Textures": https://www.cadhatch.com/seamless-water-textures | Royalty Free (come indicato sul sito; la pagina non riporta il testo della licenza) |
| Normal map mare | `textures/water_normal.jpg` | Cadhatch, stessa pagina della texture del mare | Royalty Free (come sopra) |

Lavorazione dello skybox: l'immagine equirettangolare è stata corretta nell'esposizione con GIMP e
convertita in sei facce con lo strumento online Matheowis, poi rinominate `px, nx, py, ny, pz, nz`
(ordine usato da `Skybox.h`).

Tutto il codice del progetto e gli shader sono originali o derivati dal template del laboratorio.
