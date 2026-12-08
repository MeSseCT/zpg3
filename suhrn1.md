# Suhrn

1. **Splnene - kamera s pohladovou a projekcnou transformaciou.** Trieda `Camera` uchovava pohladovu a projekcnu maticu. Pohlad sa pocita pomocou `glm::lookAt()` a perspektiva pomocou `glm::perspective()`. Pomer stran sa aktualizuje podla rozmerov okna. Vertex shader pouziva poradie `projectionMatrix * viewMatrix * modelMatrix`.

2. **Splnene - prechadzanie lesom a rozhladanie.** Klavesy W/S posuvaju kameru podla smeru pohladu, A/D do stran. Pri drzani praveho tlacidla mysi sa meni smer pohladu bez zamykania kurzora. Navyse E/Q umoznuju pohyb hore a dole po svetovej osi Y.

3. **Splnene - hodiny jednym draw callom.** Pouzity je prilozeny model `Models/clock.h`. Kazde hodiny sa vykreslia jedinym volanim `glDrawArrays()`. Vertex shader rozlisuje rucicky podla farieb vrcholov a otaca ich podla systemoveho casu.

4. **Splnene - hodiny umiestnene v lese bez deformacie.** Dvoje hodiny su na roznych miestach lesa. Modelova matica sa sklada v poradi `T * R * S` a pouziva rovnaku mierku vo vsetkych osiach, cim zachovava proporcie modelu.

5. **Splnene - navrhovy vzor Observer.** Kamera uchovava zoznam pozorovatelov cez rozhranie `CameraObserver`. `ShaderProgram` toto rozhranie implementuje. Pri pohybe, rozhladani alebo zmene projekcie kamera upozorni shader a odovzda mu aktualizovane matice.
