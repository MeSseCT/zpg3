# ZPG: teória prepojená s tvojím projektom

Tento sprievodca vysvetľuje aktuálny kód, nie ideálnu implementáciu podľa názvov tried. Doplnkové ukážky sú výslovne označené; nie sú zmenou programu. Čísla riadkov zodpovedajú stavu pri príprave 19. 11. 2026.

Podklady:

- [Priprava ZPG.pdf](</Users/tduraj/Downloads/Priprava ZPG.pdf>), 18 PDF strán. Strany 12 a 14 obsahujú obrázkové vysvetlenia transformácií a rotácie; strana 18 je prázdna.
- [zpg_vypisky.pdf](/Users/tduraj/Downloads/zpg_vypisky.pdf), 34 PDF strán. Prvé tri strany sú obsah.

Strany uvedené ďalej sú poradie strán v PDF, počítané od 1.

## Ako sa z tohto učiť

Pri každej ukážke si nacvič odpoveď v poradí: **čo vidím → ktoré dáta a triedy to vytvárajú → matematický vzťah → riadok shaderu → čo sa zmení po zmene parametra**. Nestačí vedieť názov funkcie `glm::perspective`; potrebuješ vedieť, čo je jej vstup a čo vznikne na výstupe.

Odporúčané poradie: kapitoly 1 až 5, potom osvetlenie a normály, textúry, výber objektov, skybox a napokon témy, ktoré v projekte nemáš. Scény čítaj s otvoreným zodpovedajúcim C++ súborom a dvojicou shaderov.

## Mapa PDF → téma → kód

| Téma | Príprava PDF | Výpisky PDF | Kde to ukážeš v projekte |
|---|---|---|---|
| 1. Pipeline, VBO, VAO, shadery | 1–2 | 4–7 | `Model`, `DrawableObject`, `ShaderProgram`, všetky scény |
| 2. Textúry, UV, filtre, mipmapy | 3–5 | 8–11 | `Texture`, `texture.vert/.frag`, les a učebňa |
| 3. Identifikácia a unproject | 6 | 12–13 | `ForestScene::processClick`, stencil v `DrawableObject::draw` |
| 4. Phong, Lambert, Blinn–Phong | 7–8 | 14 | `LightingScene`, `phong.frag`, slnečná sústava |
| 5. Projekcia, kamera, gimbal lock | 9 | 15–18 | `Camera`, perspektívne scény 2, 3, 5, 6 |
| 6. Viditeľnosť, Z-buffer, maliar | 10–11 | 19 | depth test v `Application`, osobitné pravidlá skyboxu |
| 7. Transformácie a homogénne súradnice | 11–12 | 20–22 | `DrawableObject`, kompozit, scény 1, 4, 5 |
| 8. Rotácia 2D a 3D | 13–14 | 23–24 | `Rotation`, hodiny v `basic.vert`, obežné pohyby |
| 9. Normálová matica | 15 | 25–26 | `lighting.vert`, `texture.vert`, deformované gule |
| 10. Skybox | 16 | 27 | `Skybox`, `Cubemap`, `skybox.vert/.frag`, les |
| 11. Bézierove krivky | 17 | 28–30 | V projekte nie sú; príklad možného rozšírenia v kapitole 11 |
| 12. Typy svetiel | súvisí so 7–8 | 31–34 | ambientné a bodové áno; directional, spot a area nie |

## 1. Čo beží na CPU a čo na GPU

**CPU, C++:** vytvorí okno a OpenGL kontext, načíta dáta, zostaví scény, spracuje klávesy, spočíta matice a pošle nastavenia do GPU. **GPU, GLSL:** spracuje vrcholy, rasterizuje trojuholníky a spočíta farby fragmentov. `glm::rotate` nie je shader; je to C++ funkcia zostavujúca maticu.

Začni v [main.cpp:10](/Users/tduraj/Desktop/zpg3year/src/main.cpp:10), ktoré volá `Application::run`. [Application.cpp:192](/Users/tduraj/Desktop/zpg3year/src/Application.cpp:192) inicializuje OpenGL 3.3 Core, GLFW a GLAD. GLFW poskytuje okno, kontext a vstup; GLAD načíta vstupné body OpenGL funkcií; GLM poskytuje matematické typy a operácie.

Hlavná slučka je v [Application.cpp:330](/Users/tduraj/Desktop/zpg3year/src/Application.cpp:330). Každú snímku zistí čas, pohne kamerou, vyčistí buffery, prípadne aktualizuje hodiny a vykreslí skybox, vykreslí aktívnu scénu, spracuje čakajúci klik a vymení obrazové buffery.

`Scene` obsahuje objekty. `DrawableObject` spája **geometriu + shader + prípadnú textúru + transformáciu**. `Model` obsahuje GPU objekty VBO a VAO. Rovnaký model stromu používa veľa rôzne umiestnených objektov; nemusíš zakaždým nahrávať jeho vrcholy.

### VBO, VAO a draw call

V [Model.cpp:7](/Users/tduraj/Desktop/zpg3year/src/Model.cpp:7):

```cpp
glGenBuffers(1, &VBO);
glBindBuffer(GL_ARRAY_BUFFER, VBO);
glBufferData(GL_ARRAY_BUFFER, count * components * sizeof(float),
             vertices, GL_STATIC_DRAW);
```

VBO drží dáta. `GL_STATIC_DRAW` opisuje očakávané používanie dát; neznamená, že objekt sa nesmie pohybovať. Strom sa môže pohybovať zmenou matice bez zmeny vrcholov vo VBO.

VAO drží konfiguráciu čítania atribútov vrátane väzieb na buffery. `glVertexAttribPointer` určuje miesto atribútu, počet zložiek, typ, **stride** medzi dvoma vrcholmi a **offset** od začiatku vrcholu. Nie je to kopírovanie všetkých dát do VAO.

Textúrovaný vrchol má 8 floatov: `x y z | nx ny nz | u v`. Stride je `8 * sizeof(float)`, typicky 32 bajtov. Pozícia začína na 0, normála na 12 a UV na 24 bajtoch. `layout(location=...)` v shaderi musí zodpovedať konfigurácii VAO.

| Model / shader | location 0 | location 1 | location 2 |
|---|---|---|---|
| Trojuholník, `basic.vert` | pozícia | RGB farba | rovnaké dáta ako farba, ale nepodstatné pre túto ukážku |
| Guľa so 6 floatmi, `lighting.vert` | pozícia | normála čítaná aj ako farba, ktorá sa pri `useVertexColor=0` nepoužije | normála |
| Slnko/Zem/Mesiac s 9 floatmi | pozícia | farba | normála |
| Hodiny, `Model(..., 9, 6)` | pozícia | farba z offsetu 6 | normála z predvoleného offsetu 3 |
| Textúrované modely, `texture.vert` | pozícia | normála | UV ako `vec2` |

Pozor: argumenty `colorOffset` a `normalOffset` v `Model` sú pomenované podľa základného shaderu. Pri textúrovaných modeloch location 1 znamená normálu a location 2 UV. Rozhodujú offsety a shader, nie názvy C++ parametrov.

[Model.cpp:29](/Users/tduraj/Desktop/zpg3year/src/Model.cpp:29) robí:

```cpp
glBindVertexArray(VAO);
glDrawArrays(GL_TRIANGLES, 0, vertexCount);
```

Každé tri vstupné vrcholy tvoria trojuholník. Používaš neindexované vykreslenie; EBO a `glDrawElements` v tejto implementácii nie sú. Počet vrcholov pri `glDrawArrays` je počet položiek na spracovanie, nie počet unikátnych geometrických bodov.

### Shader, atribút, uniform a interpolácia

[ShaderProgram.cpp:15](/Users/tduraj/Desktop/zpg3year/src/ShaderProgram.cpp:15) načíta GLSL zo súboru, skompiluje vertex/fragment shader a potom ich spojí do programu. `use()` volá `glUseProgram` a vyberie program pre ďalšie vykresľovanie.

- **Vertex atribút** sa môže líšiť pre každý vrchol: poloha, normála, UV, farba.
- **Uniform** je nastavenie rovnaké pre všetky príslušné invokácie počas daného vykreslenia: napríklad matica objektu alebo poloha svetla. Medzi dvoma objektmi sa môže zmeniť.
- **`out` vertex shaderu → `in` fragment shaderu:** hodnoty sa pre fragmenty interpolujú. Predvolená interpolácia typu `smooth` je perspektívne korektná. Aj po interpolácii normálu znovu normalizuješ.
- **`gl_Position`:** homogénna poloha v clip space, nie pixelová pozícia.
- **`FragColor`:** farba kandidátskeho fragmentu; zápis môže ešte závisieť od testov a stavu pipeline.

Vertex shader v tomto projekte nepridáva trojuholníky. Fragment nie je hotový pixel: viaceré prekrývajúce sa trojuholníky môžu vytvoriť viac fragmentov pre rovnaký pixel aj bez MSAA. Geometry a tessellation shadery nepoužívaš.

**Odpoveď profesorovi:** „VBO obsahuje vrcholy, VAO popisuje ich rozloženie. C++ nastaví shader a uniformy, `glDrawArrays` spustí vykreslenie. Vertex shader transformuje vrcholy a fragment shader počíta farby rasterizovaných fragmentov.“

## 2. Cesta jedného bodu: model → svet → kamera → obraz

Pozri [texture.vert:16](/Users/tduraj/Desktop/zpg3year/shaders/texture.vert:16):

```glsl
vec4 worldPoint = modelMatrix * vec4(position, 1.0);
gl_Position = projectionMatrix * viewMatrix * worldPoint;
```

Pre stĺpcové vektory používané v projekte platí:

```text
p_world = M * p_local
p_view  = V * p_world
p_clip  = P * p_view
p_clip  = P * V * M * p_local
```

`M` hovorí, kde je model vo svete. `V` vyjadruje svet vzhľadom na kameru. `P` pripraví perspektívne premietnutie a orezanie. **Matice sa na bod aplikujú sprava doľava.**

Nasledujú kroky pevnej časti pipeline, ktoré v GLSL explicitne nepíšeš:

1. Clipping voči `-w ≤ x,y,z ≤ w` v bežnej OpenGL konvencii tohto projektu. Trojuholník pretínajúci hranicu sa môže orezať a vzniknú priesečníky, nemusí sa zahodiť celý.
2. Perspektívne delenie: `p_ndc = p_clip.xyz / p_clip.w`.
3. Viewport transformácia: NDC `[-1,1]` sa mapuje do rozmerov framebufferu.
4. Rasterizácia trojuholníkov, interpolácia, výpočet farby a testy fragmentov.

Pri štandardnom depth range:

```text
x_window = (x_ndc + 1) * width / 2 + viewport_x
y_window = (y_ndc + 1) * height / 2 + viewport_y
depth    = (z_ndc + 1) / 2
```

`glViewport` v [Application.cpp:181](/Users/tduraj/Desktop/zpg3year/src/Application.cpp:181) nastavuje výstupnú oblasť; nevytvára sám osebe perspektívnu projekciu.

**Príklad, iba na pochopenie delenia:** clip bod `(2, 0, 3, 4)` sa zmení na NDC `(0.5, 0, 0.75)`. Vo viewporte 800 × 600 je jeho spojitá okenná poloha `(600, 300)` a depth `0.875`. Výsledok potom pokrýva konkrétne vzorky pixelov podľa rasterizácie.

**Odpoveď profesorovi:** „Do `gl_Position` zapisujem clip súradnice. GPU ich po orezaní vydelí `w`, čím vzniknú NDC; viewport ich prevedie do súradníc okna.“

## 3. Homogénne súradnice, transformácie a scény 1 a 4

### Prečo štvrtá zložka

Bod zapisuješ ako `(x,y,z,1)`, smer ako `(dx,dy,dz,0)`. Translačná matica pri násobení pripočíta posun vynásobený `w`: bod sa posunie, smer nie. Nenulové homogénne súradnice `(kx,ky,kz,kw)` predstavujú ten istý konečný bod ako `(x,y,z,w)`; do kartézskych súradníc prejdeš delením `w`.

```text
T = [1 0 0 tx]       S = [sx 0  0  0]
    [0 1 0 ty]           [0 sy  0  0]
    [0 0 1 tz]           [0  0 sz  0]
    [0 0 0  1]           [0  0  0  1]
```

Afinné zobrazenie má tvar `p' = A*p + d`. Jeho zápis cez 4 × 4 maticu je jednotnejší; afinné zobrazenia sú však asociatívne aj bez tohto zápisu. Perspektívna projekcia je projektívne zobrazenie, všeobecne nie afinné.

### Kde vzniká modelová matica

[DrawableObject.cpp:20](/Users/tduraj/Desktop/zpg3year/src/DrawableObject.cpp:20) skladá:

```text
M = T(position) * R_y(rotation) * S(scale) * A(time)
```

`A` je voliteľná priradená transformácia. Najprv sa na vrchol aplikuje `A`, potom mierka, rotácia objektu a nakoniec jeho posun. [CompositeTransformation.cpp:8](/Users/tduraj/Desktop/zpg3year/src/CompositeTransformation.cpp:8) násobí matice v poradí pridania.

Transformácie sú **asociatívne, ale spravidla nekomutatívne**: môžeš meniť zátvorkovanie `A*(B*C) = (A*B)*C`; nemôžeš bez zmeny výsledku prehadzovať `A*B` na `B*A`.

### Scéna 1: prečo kláves O zmení otáčanie na obiehanie

[Application.cpp:285](/Users/tduraj/Desktop/zpg3year/src/Application.cpp:285) vytvorí posun o 0.8 po X a rotáciu okolo Z s uhlovou rýchlosťou 0.6 rad/s. Kláves `O` v [Application.cpp:137](/Users/tduraj/Desktop/zpg3year/src/Application.cpp:137) prehodí ich poradie.

```text
T * R * p: najprv otoč model pri počiatku, potom ho odsuň.
R * T * p: najprv model odsuň, potom otoč aj jeho posun okolo počiatku.
```

V druhom prípade sa mení poloha lokálneho počiatku objektu, preto objekt obieha. Ilustrácia s `p=(0,0)`, `T=(0.8,0)` a otočením 90°:

```text
T * R * p = (0.8, 0)
R * T * p = (0, 0.8)
```

Toto vysvetľuje vnútorný kompozit. V skutočnej scéne je ešte vonkajšie `S(0.4)` z `DrawableObject`, takže bez ďalších zásahov je polomer tejto trajektórie 0.32, nie 0.8. Vrcholový model navyše nemusí mať ťažisko presne v lokálnom počiatku; otáčaš okolo počiatku modelu.

### Scéna 4: prečo `matrix[3][3] = 5` zmenší model

[Application.cpp:293](/Users/tduraj/Desktop/zpg3year/src/Application.cpp:293) vytvorí diagonálnu maticu `(1,1,1,5)`. GLM používa indexovanie `[stĺpec][riadok]`; v tomto prípade ide o posledný diagonálny prvok.

```text
(x,y,z,1) → (x,y,z,5) → po delení w: (x/5,y/5,z/5)
```

V tejto scéne sú view a projection základného shaderu identické matice, takže sa efekt ukáže priamo. Nie je to bežná afinná modelová matica s posledným riadkom `(0,0,0,1)`. Je to ukážka významu homogénnej zložky a delenia `w`.

**Otázka:** Čo by znamenalo vynásobiť všetky štyri homogénne zložky rovnakým nenulovým číslom? **Odpoveď:** Po delení `w` by konečný bod zostal rovnaký.

## 4. Rotácia, hodiny a slnečná sústava

### 2D a 3D rotačné matice

Pre aktívne otočenie bodu proti smeru hodinových ručičiek v rovine XY:

```text
x' = x*cos(a) - y*sin(a)
y' = x*sin(a) + y*cos(a)

R = [cos(a) -sin(a)]
    [sin(a)  cos(a)]
```

Vznikne rozložením otočených bázových vektorov: `(1,0)` sa zmení na `(cos(a),sin(a))` a `(0,1)` na `(-sin(a),cos(a))`. Rotácia súradnicovej sústavy je pasívna zmena a používa opačný uhol; nezamieňaj tieto dve interpretácie.

```text
Rx = [1  0       0     ]   Ry = [cos(a)  0 sin(a)]   Rz = [cos(a) -sin(a) 0]
     [0 cos(a) -sin(a)]        [0       1   0   ]        [sin(a)  cos(a) 0]
     [0 sin(a)  cos(a)]        [-sin(a) 0 cos(a)]        [0       0      1]
```

V homogénnej 4 × 4 verzii pridáš posledný diagonálny prvok 1. Rotácia okolo ľubovoľného stredu `c` je `T(c) * R * T(-c)`. Najprv stred presunieš do počiatku, potom otočíš a posunieš späť.

[Rotation.cpp:9](/Users/tduraj/Desktop/zpg3year/src/Rotation.cpp:9) používa `angle + speed*time`. Uhol je v radiánoch, rýchlosť v rad/s. Jeden celý obeh pri rýchlosti 0.4 rad/s trvá `2*pi/0.4`, približne 15.7 s. Absolútny čas sa používa na analytické otáčanie; kamera sa pohybuje pomocou `deltaTime`, aby rýchlosť nezávisela od FPS.

### Hodiny v lese: jeden draw call na jedny hodiny

[ForestScene.cpp:106](/Users/tduraj/Desktop/zpg3year/src/ForestScene.cpp:106) vezme systémový lokálny čas a odošle tri uhly:

```text
secondsAngle = seconds * 6°
minutesAngle = (minutes + seconds/60) * 6°
hoursAngle   = (hours mod 12 + (minutes + seconds/60)/60) * 30°
```

Vektoru `clockAngles` zodpovedá poradie hodiny, minúty, sekundy. `glm::radians` prevedie stupne na radiány.

[basic.vert:31](/Users/tduraj/Desktop/zpg3year/shaders/basic.vert:31) rozlíši ručičky podľa pôvodnej farby vrcholu: červená používa sekundy, zelená minúty, modrá hodiny. Farba tu teda slúži aj ako označenie časti modelu. Ostatné časti dostanú uhol 0.

```glsl
point.xy = mat2(cos(angle), sin(angle),
                -sin(angle), cos(angle)) * point.xy;
```

GLSL konštruuje maticu po stĺpcoch, preto tento zápis znamená štandardnú rotačnú maticu vyššie. CPU neprepisuje vrcholy ani nekreslí každú ručičku samostatne. GPU v jednom vykreslení otočí iba príslušné vrcholy. Dvoje hodiny znamenajú dva draw cally, nie jeden spoločný pre obe.

`point.x = -point.x` pred rotáciou zrkadlí model po X. `lighting.vert` má aj verziu otáčajúcu normály, ale skutočné hodiny v lese používajú `basic.vert` spolu s `attenuation.frag`. Nehovor pri obhajobe, že hodiny v lese používajú Phong.

### Scéna 5: Zem a Mesiac

[SolarSystemScene.cpp:49](/Users/tduraj/Desktop/zpg3year/src/SolarSystemScene.cpp:49):

```text
EarthOrbit = R_orbitEarth * T_distanceEarth
M_earth    = EarthOrbit * R_spinEarth * S_earth
M_moon     = EarthOrbit * R_orbitMoon * T_distanceMoon * S_moon
```

Zem sa najprv zmenší a otočí okolo vlastnej osi, potom sa odsunie od Slnka a obieha. Mesiac zdedí polohu Zeme cez spoločný `EarthOrbit` a pridá vlastný obeh. **Nededí zemskú mierku ani jej rotáciu okolo vlastnej osi.** Keby si pre Mesiac použil celú `earthTransform`, zdedil by aj tieto nežiaduce transformácie.

Zem aj Mesiac tu obiehajú okolo osi Z, teda v rovine XY. Vlastná rotácia Zeme je okolo Y. Je to demonštrácia transformácií, nie fyzikálne presná simulácia slnečnej sústavy.

**Odpoveď profesorovi:** „Kompozit mi umožňuje zdieľať iba obežnú transformáciu Zeme. Mesiac preto nasleduje jej stred, ale nezmenší sa podľa mierky Zeme a neotáča sa s jej vlastnou rotáciou.“

## 5. Kamera, perspektíva a projekcia

[Camera.cpp:13](/Users/tduraj/Desktop/zpg3year/src/Camera.cpp:13) vytvorí smer `normalize(center-eye)` a maticu `glm::lookAt(eye, eye+target, up)`. Premenná `target` je v tejto triede **smer**, nie bod. `center` je bod, na ktorý sa kamera pozerá.

Pohľadová matica je inverziou umiestnenia kamery: posun kamery doprava sa pri nezmenenej orientácii prejaví posunom sveta doľava. Vo view space je kamera v počiatku a štandardne pozerá pozdĺž zápornej osi Z.

Pohyb v [Camera.cpp:40](/Users/tduraj/Desktop/zpg3year/src/Camera.cpp:40):

```cpp
eye += direction * forward
     + normalize(cross(direction, up)) * right;
eye.y += vertical;
```

`cross` je vektorový súčin a vytvorí kolmý smer doprava. `dot` je skalárny súčin, využitý pri osvetlení. Pohyb dopredu sleduje aj sklon pohľadu, takže pri pozeraní hore kamera aj stúpa. `Q/E` pridáva pohyb po svetovej osi Y. Súčasný pohyb diagonálne nie je dodatočne normalizovaný, preto môže byť rýchlejší než pohyb iba jedným smerom.

Rozhliadanie v [Camera.cpp:51](/Users/tduraj/Desktop/zpg3year/src/Camera.cpp:51) používa sférické súradnice:

```text
target.x = sin(alpha) * cos(fi)
target.y = cos(alpha)
target.z = sin(alpha) * sin(fi)
```

`fi` je azimut okolo Y; `alpha` je uhol od kladnej osi Y. Pri `alpha=pi/2` sa pozeráš vodorovne. Obmedzenie `alpha` mimo 0 a pi zabraňuje rovnobežnosti smeru pohľadu a `up`, pri ktorej by sa vektorový súčin pre kamerovú bázu stal nulovým. Nie je to implementácia kvaterniónov.

### Projekčná matica

[Camera.cpp:63](/Users/tduraj/Desktop/zpg3year/src/Camera.cpp:63):

```cpp
projectionMatrix = glm::perspective(verticalFov, aspect, 0.1f, 100.0f);
```

- `verticalFov`: bežne 60°, musí byť v radiánoch. Väčšie FOV ukáže širšiu scénu a pri nezmenenej pozícii zmenší jej objekty na obraze.
- `aspect = framebufferWidth / framebufferHeight`: bráni deformácii obrazu pri zmene pomeru strán.
- `near=0.1`, `far=100`: orezávacie roviny; nejde o rýchlosť alebo mierku objektu.
- Pri svetelnej scéne `fitNarrowWindow` rozširuje vertikálne FOV v úzkom okne, aby sa zachoval väčší horizontálny záber.

Pre bežnú OpenGL perspektívu so stĺpcovými vektormi a `f=1/tan(fovy/2)`:

```text
P = [f/aspect  0       0               0        ]
    [0         f       0               0        ]
    [0         0   -(far+near)/(far-near)  -2*far*near/(far-near)]
    [0         0      -1               0        ]
```

Preto `w_clip=-z_view`, teda vzdialenejšie body vpredu majú väčšie kladné `w`; po delení sa javia menšie. Hĺbka v depth bufferi pri perspektíve nie je lineárna vzdialenosť v metroch. Príliš malé near voči far zhoršuje rozdelenie presnosti a môže zvyšovať z-fighting.

Ortografická projekcia používa rovnobežné paprsky a nemení obrazovú veľkosť podľa vzdialenosti. `glm::ortho` v projekte nevoláš. Scény 1 a 4 majú v základnom shaderi identické view/projection matice; nejde o kamerové perspektívne scény.

**Gimbal lock:** singularita parametrizácie rotácie Eulerovými uhlami, pri ktorej sa stráca nezávislosť dvoch rotačných osí. Svet sa tým nestáva dvojrozmerným. Kvaternióny sú vhodná alternatíva na reprezentáciu a interpoláciu 3D orientácie; v tvojom kóde použité nie sú.

### Observer od kamery po shader

`Camera::notify()` → `CameraObserver::updateCamera()` → [ShaderProgram.cpp:96](/Users/tduraj/Desktop/zpg3year/src/ShaderProgram.cpp:96) → nastavenie `viewMatrix` a `projectionMatrix`. Kamera tak nemusí vedieť, ktoré konkrétne scény používajú jej matice. Modelová matica sa nastavuje zvlášť pre každý objekt pri draw calle.

## 6. Phongovo osvetlenie a typy svetiel

V [phong.frag:18](/Users/tduraj/Desktop/zpg3year/shaders/phong.frag:18) sa osvetlenie počíta pre fragment vo **view space**. Všetky smerové vektory musia byť v rovnakom priestore.

```glsl
vec3 N = normalize(viewNormal);
vec3 lightViewPosition = vec3(viewMatrix * vec4(lightPosition, 1.0));
vec3 L = normalize(lightViewPosition - viewPosition);
vec3 V = normalize(-viewPosition);
```

`N` je normála, `L` smer z povrchu ku svetlu, `V` smer z povrchu ku kamere. Kamera je vo view space v `(0,0,0)`, preto sa smer ku kamere píše `0-viewPosition`. Poloha svetla vstupuje z C++ vo world space a shader ju musí previesť do view space.

### Tri zložky a ich význam

```text
C = ambient + diffuse + specular
ambient  = ka * ambientColor * surfaceColor
diffuse  = kd * max(dot(N,L),0) * lightColor * surfaceColor
specular = ks * pow(max(dot(R,V),0),h) * lightColor
R        = reflect(-L,N)
```

RGB násobenia v týchto vzťahoch sú po zložkách. `dot` vráti jedno číslo. Pri normalizovaných vektoroch `dot(N,L)=cos(uhol)`: 1 pri súhlasnom smere, 0 pri kolmosti a záporné číslo pri odvrátení. `max(...,0)` odstráni záporné svetlo.

Ambientná zložka je konštantné priblíženie nepriameho osvetlenia. Difúzna opisuje matný rozptyl podľa natočenia povrchu a nezávisí priamo od polohy pozorovateľa. Spekulárna tvorí odlesk závislý aj od kamery. `reflect` potrebuje dopadajúci smer, preto sa použije `-L`. Vyššie `shininess` spraví užší odlesk; napríklad `0.8^32` je oveľa menšie než `0.8^1`.

Kód počíta specular iba ak `lambert>0`. Bez ambientnej zložky by odvrátená strana pri tomto modeli bola čierna. Phong je empirický model, nie plná simulácia svetla. **Phongov model osvetlenia** nie je to isté ako **Phongovo tieňovanie**, ktoré označuje interpoláciu normál a výpočet osvetlenia po fragmentoch. Tvoja implementácia robí výpočet po fragmentoch; Gouraudovo tieňovanie by počítalo osvetlenie na vrcholoch a interpolovalo výslednú farbu.

[blinn.frag:43](/Users/tduraj/Desktop/zpg3year/shaders/blinn.frag:43) mení výpočet odlesku:

```text
H = normalize(L+V)
specularFactor = pow(max(dot(N,H),0),h)
```

`H` je polovičný smer medzi svetlom a kamerou. Rovnaké exponenty v Phong a Blinn–Phong nemusia vyrobiť rovnako široký odlesk. V projekte má Phong predvolene 32 a Blinn–Phong 128.

`ambient.frag` počíta iba ambientnú zložku. `lambert.frag` počíta iba difúznu, ale aktuálne ho žiadny z konštruktorov scén nenačítava. Existencia súboru shaderu neznamená, že je aktívne použitý.

### Útlm a typ svetla

[attenuation.frag:31](/Users/tduraj/Desktop/zpg3year/shaders/attenuation.frag:31) a [texture.frag:29](/Users/tduraj/Desktop/zpg3year/shaders/texture.frag:29):

```text
d = length(lightPosition - worldPosition)
attenuation = 1 / (kc + kl*d + kq*d*d)
```

Pre parametre lesa `kc=1`, `kl=0.09`, `kq=0.032` je pri `d=10` útlm približne `0.196`. Konštantná, lineárna a kvadratická časť sú praktický model; nie automaticky čistý fyzikálny zákon `1/d²`.

| Typ | Čo potrebuje | Čo máš v projekte |
|---|---|---|
| Ambientné | farba a intenzita | `ambient.frag`, tiež časť Phong/Blinn |
| Bodové | poloha; smer ku každému fragmentu sa dopočíta | Phong/Blinn, vzdialenostný útlm lesa |
| Smerové | spoločný smer, bežne bez vzdialenostného útlmu | nie je implementované |
| Kužeľové | poloha, smer, vnútorný/vonkajší uhol | nie je implementované |
| Plošné | plocha a integrácia alebo aproximácia príspevkov | nie je implementované |

**Dôležitý rozdiel:** `phong.frag` a `blinn.frag` majú bodové svetlo podľa polohy, ale neobsahujú vzdialenostný útlm. `attenuation.frag` má útlm, ale nepočíta Phongovu difúznu a spekulárnu zložku. Názvy si nezamieňaj s úplným modelom.

Slnko v scéne 5 používa `ambientStrength=1`, takže vyzerá samosvietiace. Zem a Mesiac majú zvlášť nastavené `lightPosition=(0,0,0)`. Samotné nakreslenie žltej gule nezačne automaticky osvetľovať okolie. Projekt nepočíta vrhané tiene; stmavenie odvrátenej strany nie je shadow mapping.

**Doplňujúca teória k spot lightu:** ak `L` smeruje z fragmentu ku svetlu a `d` zo svetla do scény, porovnávaš `dot(L,-d)` s kosínusmi cutoff uhlov. Pre plynulý okraj sa použije `clamp((cosTheta-cosOuter)/(cosInner-cosOuter),0,1)`. Skalárny súčin je kosínus uhla, nie uhol samotný.

## 7. Normálová matica: význam, odvod a scéna 2

Normála nie je poloha vrcholu. Musí zostať kolmá na transformovaný povrch, inak sa zle vypočíta `dot(N,L)` aj odlesk. Samotná normalizácia opraví dĺžku, nie chybný smer.

Nech `A=mat3(modelMatrix)` je invertibilná lineárna časť transformácie a `t` tečný vektor. Pôvodne platí `nᵀt=0`. Po transformácii je `t'=A*t`. Zvoľme `n'=N*n` tak, aby kolmosť zostala zachovaná:

```text
(N*n)ᵀ * (A*t) = nᵀ * Nᵀ * A * t = 0
Nᵀ * A = I je vhodná voľba zachovávajúca túto podmienku.
N = (A⁻¹)ᵀ
```

Veľkosť normály sa napokon znormalizuje; z geometrického hľadiska je podstatný jej správny kolmý smer. Pri nulovej mierke je matica singulárna a tento vzťah nemožno použiť.

[lighting.vert:63](/Users/tduraj/Desktop/zpg3year/shaders/lighting.vert:63):

```glsl
mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
worldNormal = normalMatrix * localNormal;
viewNormal = mat3(viewMatrix) * worldNormal;
```

Kamera má ortonormálnu rotačnú bázu, preto jej 3 × 3 časť stačí na zmenu world normály do view space. Ekvivalentne by sa dala zostaviť normálová matica z celého model-view. Projekčnou maticou sa normály pre osvetlenie v tomto priestore netransformujú.

Pri čistej rotácii je inverzne transponovaná matica tá istá rotácia. Pri uniformnej nenulovej mierke sa správna a jednoduchá transformácia líšia iba celkovým faktorom; normalizácia tento faktor odstráni. **Neuniformná mierka a shear sú dôvod, prečo všeobecne potrebuješ inverse-transpose.**

### Číselný príklad, ktorý sa dá povedať na tabuli

```text
t=(1,1), n=(-1,1), teda n·t=0.
A=diag(2,1) → t'=(2,1).
Nesprávne: A*n=(-2,1), dot s t' je -4+1=-3.
Správne: A⁻ᵀ*n=(-0.5,1), dot s t' je -1+1=0.
```

Aj po normalizácii nesprávneho vektora by jeho dot s tečnou zostal nenulový.

### Čo je v scéne s guľami zámer a čo chyba

[LightingScene.cpp:3](/Users/tduraj/Desktop/zpg3year/src/LightingScene.cpp:3) vytvára štyri gule okolo svetla v počiatku a malú značku svetla. Tretia a štvrtá guľa majú pridanú neuniformnú mierku `(1.8,0.5,1)`; so základnou mierkou 0.8 je výsledná mierka `(1.44,0.4,0.8)`. Prvá guľa má `shininess=1`, ostatné príslušné programy predvolene 32.

Ukážka „wrong normal“ má chybu: pred `wrongNormalShader.setUniform("useCorrectNormalMatrix",0)` chýba `wrongNormalShader.use()`. Setter zistí location z jedného programu, ale `glUniform` zapisuje do práve aktívneho programu. Zámer ukážky sa preto nemusí prejaviť správne. Tento shader navyše nedostal rovnakú polohu svetla a ambient ako porovnávaná správna verzia.

**Odpoveď profesorovi:** „Chcem porovnať neuniformne škálované objekty so správnou a nesprávnou transformáciou normál. Matematicky je správna inverse-transpose. Aktuálne však treba opraviť aktiváciu programu a zjednotiť svetelné parametre, aby bol experiment čistý.“

## 8. Textúry: od PNG po farbu fragmentu

Otvor [Texture.cpp:7](/Users/tduraj/Desktop/zpg3year/src/Texture.cpp:7), [texture.vert:3](/Users/tduraj/Desktop/zpg3year/shaders/texture.vert:3) a [texture.frag:20](/Users/tduraj/Desktop/zpg3year/shaders/texture.frag:20).

1. `stbi_load` načíta PNG/JPG do CPU pamäte a v tejto triede vynúti 4 kanály RGBA.
2. `glGenTextures`, `glBindTexture` a `glTexImage2D` vytvoria textúru a nahrajú dáta do GPU.
3. `glGenerateMipmap` vytvorí menšie verzie obrázka.
4. `glTexParameteri` nastaví filtre a opakovanie.
5. Objekt pri vykreslení zavolá `texture->bind(0)` a nastaví sampler na číslo 0.
6. Vertex shader odovzdá UV a fragment shader vzorkuje `texture(textureUnitID, uv)`.

**Textúrový objekt a textúrová jednotka nie sú to isté.** `textureID` identifikuje objekt textúry. `glActiveTexture(GL_TEXTURE0+unit)` vyberie jednotku a `glBindTexture` do nej naviaže textúru. Uniform `sampler2D` obsahuje číslo jednotky, nie `textureID` a nie hodnotu enumu `GL_TEXTURE0`.

Texel je prvok textúry; pixel je prvok výsledného obrazu. UV sú uložené pri vrcholoch a interpolujú sa po trojuholníku. UV v `[0,1]²` popisujú celý obrázok bez ohľadu na jeho rozlíšenie. `GL_REPEAT` definuje opakovanie mimo tohto rozsahu; napríklad u=1.2 sa opakuje na rovnakom mieste vzoru ako u=0.2. Samotný veľký scale podlahy nemení počet opakovaní textúry, ak UV zostanú 0 až 1.

`GL_LINEAR` pri zväčšovaní 2D textúry bilineárne interpoluje okolité texely. `GL_LINEAR_MIPMAP_LINEAR` pri zmenšovaní interpoluje v dvoch susedných mipmap úrovniach a medzi nimi: trilineárna filtrácia. Mipmapy obmedzujú blikanie/aliasing malých vzdialených vzorov. Anizotropná filtrácia v tvojom kóde nastavená nie je.

### Čo presne robí tvoj texture.frag

```text
C = textureRGB * tint * (0.7 + 0.3*abs(normalizedNormal.y)) * attenuation
```

Nie je to Phong ani Lambert: nepoužíva sa `dot(N,L)` a odlesk chýba. Faktor podľa absolútnej Y zložky normály rozjasní vodorovné plochy viac než zvislé; nahor aj nadol otočené plochy dostanú rovnaký faktor. `lightPosition` ovplyvňuje len vzdialenostný útlm.

Textúra sa číta cez `.rgb` a výstupné alfa je vždy 1, takže prípadná alfa PNG sa tu nepoužíva na priehľadnosť. V projekte nie je zapnuté alfa blendingové vykresľovanie.

V učebni [ClassroomScene.cpp:21](/Users/tduraj/Desktop/zpg3year/src/ClassroomScene.cpp:21) nastavíš `kc=1, kl=0, kq=0`: útlm je všade 1 a presun svetla výsledok tohto shaderu nezmení. Stále zostáva farebná textúra a jednoduchý faktor podľa normály.

Normal map je iná vec než normálová matica: mapa je textúra detailných smerov povrchu, matica transformuje normály medzi priestormi. V aktuálnom projekte normal mapping, specular mapy ani PBR materiály nie sú.

## 9. Viditeľnosť, stencil a kliknutie v lese

### Z-buffer

[Application.cpp:326](/Users/tduraj/Desktop/zpg3year/src/Application.cpp:326) zapína depth test. Na začiatku snímky sa depth vyčistí na predvolenú hodnotu 1. Pri `GL_LESS` vyhrá fragment s menšou hĺbkou a aktualizuje depth aj výslednú farbu podľa ostatných testov a zápisových masiek.

Pre nepriehľadné objekty tak nemusíš triediť objekty od najvzdialenejšieho. Výnimkou sú napríklad rovnaké hĺbky a ďalšie efekty závislé od poradia. Z-fighting vzniká pri takmer rovnakých hĺbkach a obmedzenej presnosti. Early depth test je možná optimalizácia GPU, nie bezpodmienečná záruka poradia pre každý shader a hardvér.

Maliarov algoritmus triedi geometriu zozadu dopredu a bližšia farba prekreslí vzdialenejšiu. Problémy má s pretínajúcimi sa a cyklicky sa zakrývajúcimi plochami. Tvoj `Scene::draw` netriedi: prechádza objekty v poradí uloženia. Priehľadné miešanie by potrebovalo ďalšie pravidlá; projekt vykresľuje použité materiály ako nepriehľadné.

### Stencil povie KTORÝ objekt, depth pomôže určiť KDE

Pri vytvorení okna sa vyžiada 8 stencil bitov. Používaš rozsah 1 až 255, pretože 0 znamená pozadie. V hlavnej slučke sú zapnuté testy a operácia:

```cpp
glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
```

Tri argumenty znamenajú: čo robiť pri neúspešnom stencil teste, pri úspešnom stencil ale neúspešnom depth teste, a keď prejdú oba. Tu sa ID zapíše iba pri úspechu oboch testov.

[DrawableObject.cpp:17](/Users/tduraj/Desktop/zpg3year/src/DrawableObject.cpp:17):

```cpp
glStencilFunc(GL_ALWAYS, id, 0xFF);
glStencilMask(0xFF);
```

`GL_ALWAYS` znamená, že stencil porovnanie vždy prejde; referenčné `id` je hodnota pre následný `GL_REPLACE`. `0xFF` pokrýva 8 bitov. Prvá maska je porovnávacia; `glStencilMask` je maska zápisu. Zakrytý fragment s neúspešným depth testom ID neprepíše.

### Celá cesta kliknutia

`handleMouseButton` uloží kurzor a príznak. Klik sa vyhodnotí po vykreslení aktuálnej scény, pred výmenou bufferov. [ForestScene.cpp:124](/Users/tduraj/Desktop/zpg3year/src/ForestScene.cpp:124) prevedie súradnice okna na pixely framebufferu:

```cpp
int x = int(cursorX * framebufferWidth / windowWidth);
int y = framebufferHeight - 1
      - int(cursorY * framebufferHeight / windowHeight);
```

Škálovanie rieši aj Retina/HiDPI rozdiel medzi logickými rozmermi okna a framebufferom. Prevrátenie Y je potrebné, lebo kurzor má počiatok hore a `glReadPixels` dole.

```cpp
glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
glReadPixels(x, y, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);
```

`GL_UNSIGNED_INT` určuje typ výsledku čítania; nerobí z 8-bitového stencil bufferu 32-bitový. Získané ID vyhľadáš v `Scene`. Pri kliknutí na bežný objekt ho odstrániš. Pri kliknutí na podlahu zistíš world polohu a pridáš strom.

### Unproject a jeho matematika

Zo samotného `(x,y)` v perspektívnom obraze nevieš určiť jeden 3D bod; zodpovedá mu lúč. Depth vyberie bod na viditeľnom povrchu:

```text
x_ndc = 2*x_window/width - 1
y_ndc = 2*y_window/height - 1
z_ndc = 2*depth - 1
q = inverse(P*V) * (x_ndc,y_ndc,z_ndc,1)
p_world = q.xyz/q.w
```

`glm::unProject(screenPosition, cameraView, cameraProjection, viewport)` toto vykoná. Druhý parameter GLM sa síce označuje ako model-view, ale ty posielaš iba view; výsledkom je preto **world space**. S plnou maticou `V*M` by výsledok bol v lokálnom priestore príslušného modelu.

Na novom strome použiješ `worldPosition.x`, `worldPosition.z` a Y nastavíš na 0, aby stál na úrovni pôvodných stromov. Podlaha je na Y=-0.02. ID čítané zo stencil je identita objektu; depth samotná identitu neobsahuje.

Limit: `Scene::add` pri plných 255 ID ticho nepridá objekt. Vstupy kliknutia nemajú ochranu proti nulovým rozmerom/out-of-bounds. Tieto obmedzenia nezamieňaj s princípom unproject.

**Odpoveď profesorovi:** „Stencil mi povie ID viditeľného objektu. Depth mi spolu so súradnicami kurzora umožní pomocou inverznej projekcie zrekonštruovať world bod. Sú to dve rozdielne informácie.“

## 10. Skybox: prečo sa javí nekonečne ďaleko

[Cubemap.cpp:7](/Users/tduraj/Desktop/zpg3year/src/Cubemap.cpp:7) načíta šesť 2D obrázkov do jedného cubemap objektu pre +X, -X, +Y, -Y, +Z, -Z. Cubemap nie je objemová 3D textúra s voxelmi. Jej vstupom pri vzorkovaní je **3D smer**, podľa ktorého sa vyberie stena a miesto na nej.

[skybox.frag:5](/Users/tduraj/Desktop/zpg3year/shaders/skybox.frag:5):

```glsl
uniform samplerCube skybox;
FragColor = texture(skybox, textureDirection);
```

[skybox.vert:16](/Users/tduraj/Desktop/zpg3year/shaders/skybox.vert:16):

```glsl
mat4 rotationOnlyView = mat4(mat3(viewMatrix));
vec4 projectedPosition = projectionMatrix * rotationOnlyView * vec4(position,1.0);
gl_Position = projectedPosition.xyww;
```

Odstránenie translácie znamená, že pohyb kamery nemení zdanlivú vzdialenosť pozadia a nemôžeš z neho vyletieť. Rotácia kamery sa zachová, takže pri rozhliadaní vidíš iný smer oblohy. `xyww` nastaví `z_clip=w_clip`, takže po delení je `z_ndc=1` a depth=1.

[Skybox.cpp:47](/Users/tduraj/Desktop/zpg3year/src/Skybox.cpp:47) počas draw nastaví:

```cpp
glStencilMask(0x00);
glDepthMask(GL_FALSE);
glDepthFunc(GL_LEQUAL);
```

Depth test sa nevypína; vypína sa **zápis** hĺbky. `LEQUAL` umožní pozadiu s depth 1 prejsť proti vyčistenému bufferu s depth 1. Skybox nezapíše objektové ID a nezablokuje ďalšiu geometriu. Po vykreslení sa vrátia `GL_LESS`, depth zápis a stencil zápis.

V tomto projekte sa skybox vykresľuje ako prvý iba v lese. Netreba po ňom znovu čistiť depth buffer, pretože doň nezapisoval. Vykreslenie oblohy samo osebe neznamená, že cubemap poskytuje osvetlenie alebo odrazy objektom; environment lighting implementované nie je.

## 11. Bézierove krivky: teória, ktorú v projekte zatiaľ nemáš

Kruhové dráhy planét vznikajú rotáciami, nie Bézierovými krivkami. Nenašiel som triedu, shader ani výpočet Bernsteinových polynómov v aktívnych zdrojoch projektu.

Lineárna interpolácia dvoch bodov je `(1-t)*A+t*B`, pre t od 0 do 1. Kvadratická krivka:

```text
B(t) = (1-t)²*P0 + 2*(1-t)*t*P1 + t²*P2
```

Kubická krivka:

```text
B(t) = (1-t)³*P0 + 3*(1-t)²*t*P1 + 3*(1-t)*t²*P2 + t³*P3
```

Všeobecne `B(t)=sum(b_i,n(t)*P_i)`, kde `b_i,n(t)=binomial(n,i)*(1-t)^(n-i)*t^i`. Stupeň n používa n+1 riadiacich bodov. Váhy sú na intervale [0,1] nezáporné a ich súčet je 1, preto krivka zostáva v konvexnom obale riadiacich bodov. Začína v P0 a končí v Pn; vnútornými bodmi všeobecne neprechádza. Má afinnú invarianciu: transformovať riadiace body a potom vypočítať krivku je to isté ako vypočítať krivku a transformovať jej body.

De Casteljau opakuje lineárne interpolácie susedných bodov až po jediný výsledok. Pre kubickú krivku sú krajné derivácie `B'(0)=3*(P1-P0)` a `B'(1)=3*(P3-P2)`. Určujú smer výjazdu a príjazdu. Konštantný prírastok t nezaručuje konštantnú rýchlosť v priestore; na to treba pracovať s dĺžkou oblúka.

**Ilustračný doplnok, v projekte nie je:** takto by si mohol počítať polohu lode na krivke a odovzdať ju do translácie:

```cpp
glm::vec3 cubicBezier(float t, glm::vec3 p0, glm::vec3 p1,
                      glm::vec3 p2, glm::vec3 p3)
{
    float u = 1.0f - t;
    return u*u*u*p0 + 3.0f*u*u*t*p1
         + 3.0f*u*t*t*p2 + t*t*t*p3;
}
// Namiesto kruhového obiehania by si z B(t) vytvoril T(B(t)).
// Pri skoku t z 1 na 0 sa otvorená krivka nevráti spojito na začiatok.
```

## 12. Ako obhájiť každú scénu za jednu minútu

| Kláves | Čo povedať a čo otvoriť | Nadväzujúca otázka |
|---|---|---|
| 1 | Trojuholník má farby vrcholov a kompozit translácie a rotácie. `O` prehodí T/R. `Application.cpp:285`, `basic.vert`, `basic.frag`. | Prečo poradie mení dráhu? Prečo je skutočný polomer 0.32? |
| 2 | Štyri gule, bodové svetlo v počiatku, jedna široký odlesk, dve neuniformne škálované. `LightingScene`, `lighting.vert`, `phong.frag`. | Odvoď normálovú maticu; prečo nepomôže iba normalize? Upozorni na chybu nastavenia programu. |
| 3 | Jeden zdieľaný stromový model, veľa transformácií, útlm, textúry, hodiny, skybox a výber cez stencil/depth. `ForestScene`. | Vysvetli celý klik; prečo na 3D bod nestačí x/y? Ako sa hodiny kreslia jedným volaním? |
| 4 | Zmena posledného diagonálneho prvku na 5 ukazuje význam w. `Application.cpp:293`. | Čo sa stane po perspective divide? Je to štandardná afinná modelová matica? |
| 5 | Hierarchické obehy, Zem Phong, Mesiac Blinn–Phong, Slnko ambient. `SolarSystemScene`. | Prečo Mesiac nededí celý model Zeme? Vyžaruje nakreslené Slnko automaticky svetlo? |
| 6 | Učebňa používa modely s pozíciou, normálou a UV; korekciu orientácie -90° okolo X; objekty zdieľajú modely. `ClassroomScene`. | Čo sa stane po presune svetla pri vypnutom útlme? Ako sa rozlišuje textúrový objekt a jednotka? |

Oprava orientácie učebne prevádza orientáciu dodaných modelov do sveta aplikácie. Tabuľa používa rovinný model, vlastnú rotáciu a neuniformnú mierku, ale základný farebný shader, nie textúrovaný Phongov materiál.

## 13. Nepresnosti v PDF, ktoré si nezapamätaj

1. **Výpisky, str. 20–21:** afinné transformácie sú asociatívne a možno ich predpočítať aj v tvare dvojice `(A,d)`. Homogénne matice zjednodušujú zápis; nedovoľujú ľubovoľne prehadzovať poradie. `T*R` a `R*T` v scéne 1 dokazujú rozdiel.
2. **Schéma pipeline, str. 4:** pri stĺpcových vektoroch je správny výsledný súčin `P*V*M`, hoci kroky slovne opisujeme ako model, view, projection.
3. **Projekcia, str. 17:** projekčná matica produkuje homogénne clip súradnice. Rozsah NDC [-1,1] vznikne až po delení `w`; v clip space sa testuje proti ±w.
4. **Clipping:** vonkajší vrchol neznamená automaticky zahodenie celého trojuholníka. Orezanie môže vytvoriť priesečníky s rovinami frustra.
5. **Počet fragmentov:** viac fragmentov pre jeden pixel môže vznikať obyčajným prekrytím geometrie aj bez antialiasingu. Framebuffer neukladá zoznam všetkých týchto fragmentov.
6. **Hĺbka:** raw depth pri perspektíve nie je priamo fyzikálna vzdialenosť. Na rekonštrukciu použiješ aj projekčnú maticu.
7. **Cubemap:** je šesť 2D stien vzorkovaných smerom, nie voxelová `sampler3D` textúra.
8. **Gimbal lock:** singularita opisu orientácie, nie zmena sveta na 2D. Obmedzenie vertikálneho pohľadu tejto kamery chráni pred singularitou jej bázy; nie je to kvaterniónové riešenie všeobecných Eulerových rotácií.
9. **Ortografická projekcia:** nemá perspektívne zmenšovanie so vzdialenosťou, ale všeobecne nezachová všetky dĺžky 3D objektu v 2D obraze.
10. **Phongov vzorec:** pri implementácii treba orezať záporné skalárne súčiny; tvoj shader to robí cez `max` a podmienku pre osvetlenú stranu. Útlm, tiene a viac svetiel sa musia explicitne doplniť.

## 14. Skúška nanečisto

Najprv odpovedz nahlas bez čítania. Až potom si otvor krátku odpoveď.

<details><summary>1. Čo znamená každý faktor v P*V*M*p?</summary>
M premiestni lokálny model do sveta, V vyjadrí svet voči kamere, P prevedie view do clip space. Súčin pôsobí na stĺpcový bod sprava doľava.
</details>

<details><summary>2. Prečo bod má w=1 a smer w=0?</summary>
Translácia sa pri násobení pripočítava vynásobená w. Bod sa preto posunie, smer nie. Pre konečný homogénny bod nakoniec delíme xyz jeho nenulovým w.
</details>

<details><summary>3. Čo je rozdiel medzi VAO a VBO?</summary>
VBO je úložisko dát. VAO je konfigurácia ich čítania ako vertex atribútov vrátane bufferových väzieb.
</details>

<details><summary>4. Prečo je vo fragmente normalize(viewNormal), keď mala normála pôvodne dĺžku 1?</summary>
Neuniformná transformácia a interpolácia medzi vrcholmi všeobecne nezachovajú jednotkovú dĺžku. Skalárny súčin má vyjadrovať kosínus uhla, preto potrebuje jednotkové vstupy.
</details>

<details><summary>5. Prečo nestačí na normálu mat3(M)?</summary>
Pri neuniformnej mierke alebo shear sa tým pokazí kolmosť k povrchu. Inverse-transpose zachová n'·t'=0; normalizácia samotná zlý smer neopraví.
</details>

<details><summary>6. Prečo je pri Phongovi reflect(-L,N), ale diffuse používa dot(N,L)?</summary>
L smeruje z povrchu ku svetlu, čo vyhovuje difúznemu členu. reflect očakáva dopadajúci smer smerom na povrch, teda -L.
</details>

<details><summary>7. Čím sa líši Blinn–Phong?</summary>
Odlesk používa dot(N,H), kde H=normalize(L+V), namiesto dot(R,V). Zvyšné ambientné a difúzne zložky zostávajú obdobné.
</details>

<details><summary>8. Je texture.frag Phongov shader?</summary>
Nie. Násobí textúru farbou, faktorom podľa abs(N.y) a vzdialenostným útlmom. Nemá N·L ani zrkadlovú zložku.
</details>

<details><summary>9. Čo obsahuje sampler2D uniform nastavený na 0?</summary>
Index textúrovej jednotky 0. Konkrétny textúrový objekt sa naviaže cez glActiveTexture a glBindTexture.
</details>

<details><summary>10. Načo potrebujem pri kliknutí stencil aj depth?</summary>
Stencil určí ID objektu, depth spolu s x/y a inverznou P*V určí polohu viditeľného world bodu. Jedno nenahrádza druhé.
</details>

<details><summary>11. Prečo sa skybox neposúva a pritom reaguje na rozhliadanie?</summary>
Zo view matice odstrániš transláciu, ponecháš rotáciu. Jeho perspektívne transformovaný smer sa mení iba podľa orientácie kamery.
</details>

<details><summary>12. Prečo skybox potrebuje LEQUAL?</summary>
Shader nastaví depth na 1 a vyčistený buffer má tiež 1. S LESS by rovnosť neprešla; LEQUAL ju dovolí. Depth zápis je pritom vypnutý.
</details>

<details><summary>13. Prečo hodiny nepotrebujú samostatný objekt pre každú ručičku?</summary>
Vertex shader rozlíši časti podľa farby a aplikuje iný uhol. Všetky vrcholy modelu spracuje jeden draw call na jedny hodiny.
</details>

<details><summary>14. Prečo mesiac nezdedí mierku Zeme?</summary>
Používa spoločný earthOrbit, nie earthTransform. Dedená je len časť R_orbit*T_distance, vlastná mierka a spin Zeme zostanú mimo.
</details>

<details><summary>15. Čo by sa stalo po vypnutí depth testu?</summary>
Bez ďalších mechanizmov by neskôr kreslené nepriehľadné plochy prepisovali skôr nakreslené aj vtedy, keď sú vzdialenejšie. Poradie objektov by sa prejavilo ako chybná viditeľnosť.
</details>

<details><summary>16. Máš v projekte Bézierove dráhy, vrhané tiene a smerové slnečné svetlo?</summary>
Nie. Dráhy sú kompozity rotácií a translácií. Osvetlenie nemá shadow mapy. Slnko je ambientne zobrazený model a samostatná poloha bodového svetla pre ďalšie shadery.
</details>

<details><summary>17. Prečo rovnomerné zvyšovanie parametra Bézierovej krivky nemusí znamenať rovnomernú rýchlosť?</summary>
Veľkosť derivácie B'(t) sa po krivke mení. Na približne konštantnú priestorovú rýchlosť treba parametrizáciu alebo vyhľadávanie podľa dĺžky oblúka.
</details>

<details><summary>18. Prečo musí use() predchádzať setUniform()?</summary>
V tomto projekte glUniform zapisuje do aktuálne aktívneho programu. Location sa pritom zisťuje z programu uloženého v objekte ShaderProgram. Obe operácie musia patriť tomu istému programu.
</details>

## Kódové obmedzenia dôležité pri učení

Chyba aktivácie wrongNormalShader, rozdielne parametre porovnávaných svetiel a tichý limit 255 objektov sú súčasťou aktuálneho stavu. Pri ukončení zo scény 5 môže základný shader zostať pripojený ku kamere, ktorá zanikne skôr než on. Nejde o vlastnosti grafickej teórie, ale o chyby správy programu. Tento sprievodca ich neopravuje, aby sa ti bez zadania nemenilo správanie projektu.
