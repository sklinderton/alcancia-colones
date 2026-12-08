# Prompts para las imágenes de la alcancía

Son tres imágenes para la diapositiva «Así se vería» de la presentación. Los prompts están en inglés porque los generadores de imágenes (ChatGPT, Gemini, Midjourney, Ideogram, Firefly) siguen mejor los detalles en ese idioma. Cada prompt describe las piezas reales del diseño, para que la imagen coincida con lo que se explica en la exposición.

Las tres imágenes ya generadas están en `concepto/` y van una al lado de la otra en la diapositiva, en formato vertical 3:4:

| Imagen | Archivo |
|---|---|
| 1. La alcancía de frente | `concepto/alcancia_frente.png` |
| 2. En uso, con el teléfono | `concepto/alcancia_en_uso.png` |
| 3. Por dentro | `concepto/alcancia_por_dentro.png` |

## Datos del diseño que no deben cambiar

- Caja metálica compacta, más o menos de 30 cm de ancho, 36 cm de alto y 26 cm de fondo, que tiene que caber en un escritorio. El lector de billetes es largo por dentro, por eso la caja tiene fondo.
- Ranura de monedas: placa metálica cromada de un monedero programable tipo CH-926, con un botón pequeño de devolución y una bandeja de devolución abajo.
- Boca del lector de billetes: ranura horizontal negra de unos 8 cm con flechas LED verdes, como la de las máquinas expendedoras.
- Pantalla pequeña monocromática (OLED de 0,96") con texto blanco sobre negro.
- Dos LED de estado (verde y rojo), una rejilla para el sonido y la puerta inferior con cerradura electrónica, sin llave.
- Colores de la presentación: verde bosque oscuro con detalles dorados.

## 1. La alcancía de frente

```text
Professional product photography of a compact smart cash box for saving Costa Rican coins and banknotes, shown in a three-quarter front view on a seamless warm off-white background (#F5F1E6). The device is a sturdy desktop cabinet about 30 cm wide, 36 cm tall and 26 cm deep, made of matte deep forest green powder-coated metal (#1F3A2C) with softly rounded edges and thin brushed gold accents (#E3B341).

Front panel, upper left: a polished chrome coin-acceptor faceplate like the ones on arcade and vending machines, with a vertical coin slot and a small round coin-return button; directly below it, a small chrome coin-return cup. Front panel, upper right: a black horizontal banknote acceptor mouth about 8 cm wide with two glowing green LED arrows pointing inward, like a vending machine bill validator. Front panel, center: a small rectangular monochrome OLED screen, 0.96 inch, white text on black, showing the large number "12.350" and a smaller line below. Next to the screen: two tiny status LEDs, one green and one red (only the green one lit), and a discreet round speaker grille with small holes.

Lower half: a flush access door with a slim gold handle and a tiny amber LED that marks an electronic solenoid lock; no keyhole. A small engraved gold wordmark "Alcancía" above the door. A DC power jack on the right side.

Soft studio lighting, gentle shadow under the device, realistic materials, sharp focus, industrial design render quality, photorealistic, high detail.
```

Evitar (*negative prompt*, si la herramienta lo permite):

```text
pig shape, cartoon, toy, dollar sign, US dollars, euros, keyhole, touchscreen, huge display, extra slots, cluttered background, people, blurry, distorted text, watermark, logo of real brands
```

## 2. En uso, con el teléfono

```text
Lifestyle photograph on a wooden desk in a bright, modern Latin American home, natural morning light from a window. On the desk stands a compact matte deep forest green metal smart cash box with gold accents (about 30 cm wide and 36 cm tall), with a chrome coin slot, a black banknote acceptor mouth with green LED arrows, and a small white-on-black OLED screen showing a total. A person's hand is dropping a silver coin into the coin slot. Next to the box lies a smartphone, screen facing up, showing a clean, minimal savings app in dark green and cream colors: a large balance number "12.350" at the top, a progress bar toward a savings goal, and a short list of recent deposits. A few Costa Rican colón coins rest beside the phone. Shallow depth of field, focus on the hand and the coin slot, warm and trustworthy mood, photorealistic.
```

Evitar:

```text
dollar bills, euros, US currency, credit cards, cartoon, pig-shaped piggy bank, cluttered desk, readable brand logos, distorted hands, extra fingers, watermark
```

## 3. Por dentro

```text
Clean technical cutaway illustration of a compact smart cash box, side three-quarter view, with the side panel removed to reveal the inside, on a light warm off-white background. The cabinet is matte deep forest green metal with gold accents. Inside, clearly separated and neatly wired: at the top front, a programmable coin acceptor module (chrome faceplate, black body) that drops coins through a short chute into a coin bin at the bottom; next to it, a long black banknote validator that feeds bills into a small stacker box; on the inner back wall, a small blue ESP32 microcontroller development board, a 2-channel relay module, a small 12 V power supply and a tiny voltage converter board; behind the front panel, a small OLED display module and a buzzer; on the lower door, a compact electronic solenoid lock. Tidy cable management with thin colored wires. Isometric product-design style, soft shadows, precise and realistic components, no text labels, high detail.
```

Evitar:

```text
text labels, numbers, random letters, messy wires, exploding sparks, cartoon, pig shape, dollar signs, watermark
```

## Consejos

- **Texto:** los generadores suelen deformar los números y no conocen el símbolo ₡. Si la pantalla sale con texto raro, pedí la imagen con la pantalla en blanco y escribí el saldo encima en la diapositiva.
- **Varias versiones:** generá 3 o 4 versiones de cada imagen y quedate con la que respete mejor la ranura de monedas, la boca de billetes y la pantalla.
- **Mismo aparato:** para que las tres imágenes muestren el mismo aparato, en ChatGPT o Gemini subí la primera imagen al pedir la segunda y la tercera, con la frase: *"Use the same device design as in the attached image."*
- **Honestidad:** la diapositiva ya aclara que son imágenes de concepto generadas con IA y que el prototipo funcional es el de Wokwi. Conviene decirlo en voz alta también.
