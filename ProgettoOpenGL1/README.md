# Galeone - Visita del ponte (Computer Graphics, Progetto midterm 2)

Applicazione C++/OpenGL 3.3 core per esplorare in prima persona il ponte di un galeone,
con collisioni, due luci regolabili, shading Flat/Gouraud/Phong, Phong/Blinn-Phong,
texture 2D, cubemap e modelli OBJ.

**Autore:** Riccardo Antonellini - matricola 0001174855
**Corso:** Computer Graphics

## Requisiti software

- Windows 11, Visual Studio con workload "Sviluppo di applicazioni desktop con C++" (progetto `ProgettoOpenGL1.vcxproj`).
- Scheda grafica con supporto OpenGL 3.3 core.
- Librerie esterne (già incluse nella cartella `dependencies_GL_GLFW`, tranne GLM):

| Libreria | Uso |
|---|---|
| GLFW 3 | finestra, contesto OpenGL, input |
| GLAD | caricamento delle funzioni OpenGL |
| GLM | matematica (vettori, matrici) - solo header |
| Dear ImGui | pannello di controllo |
| stb_image | caricamento di texture e facce della cubemap |
| Assimp (vc142, `assimp-vc142-mt.dll`) | importazione dei modelli OBJ/MTL |

> DA VERIFICARE: indicare qui come viene fornito GLM (cartella del progetto, NuGet o percorso di include del progetto).

## Compilazione ed esecuzione

1. Aprire `ProgettoOpenGL1.slnx` in Visual Studio.
2. Selezionare la configurazione `Debug` o `Release` (x64) e compilare.
3. Verificare che la **Working Directory** del progetto sia `$(ProjectDir)`
   (Proprietà progetto > Debug > Working Directory). Shader, texture e modelli sono caricati con
   percorsi **relativi** (`shaders/`, `textures/`, `models/`).
4. `assimp-vc142-mt.dll` (Release) o `assimp-vc142-mtd.dll` (Debug), da `dependencies_GL_GLFW/bin`,
   deve trovarsi accanto all'eseguibile.
5. Avviare con F5 (oppure lanciare l'eseguibile dalla cartella del progetto).

Se uno shader, una texture o un modello non viene trovato, il programma stampa un messaggio sulla
console: una texture o un OBJ mancante viene saltato, uno shader mancante o errato chiude
l'applicazione in modo regolare.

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
| T | texture on/off |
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
| `Renderer.*`, `Shader.*` | disegno, luci, uniform |
| `Skybox.h` | cubemap e sfondo |
| `Camera.*`, `InputController.*` | camera in prima persona, input, spettatore |
| `Collision.*` | AABB, volume della camera, movimento con collisioni |
| `Galeone.*` | costruzione del ponte (una funzione per sezione) |
| `GuiLayer.*` | interfaccia ImGui |
| `shaders/objects.vert/.frag`, `skybox.vert/.frag` | shader GLSL 3.3 |

I file `Picker`, `ViewportManager`, `GeneraAmbiente`, `TextureLibrary` (usato) e simili del template
non utilizzati dalla visita possono essere esclusi dal progetto.

## Risorse, provenienza e licenze

| Risorsa | File | Provenienza | Licenza |
|---|---|---|---|
| Barile (OBJ) | `models/Barrel.obj` | DA COMPILARE (sito/autore, link) | DA COMPILARE |
| Campana (OBJ) | `models/Bell.obj` | DA COMPILARE (sito/autore, link) | DA COMPILARE |
| Skybox (6 facce PNG 1024x1024) | `textures/skybox/px,nx,py,ny,pz,nz.png` | Poly Haven, HDRI "Wasteland Clouds (Pure Sky)": https://polyhaven.com/a/wasteland_clouds_puresky | CC0 |
| Texture ponte | `textures/grey-cement.jpg` | PROVVISORIA, da sostituire con il legno scelto | DA COMPILARE |
| Texture mare | `textures/texture_mare.jpg` | PROVVISORIA, da sostituire | DA COMPILARE |

Lavorazione dello skybox: l'immagine equirettangolare è stata corretta nell'esposizione con GIMP e
convertita in sei facce con lo strumento online Matheowis, poi rinominate `px, nx, py, ny, pz, nz`
(ordine usato da `Skybox.h`).

Tutto il codice del progetto e gli shader sono originali o derivati dal template del laboratorio.
