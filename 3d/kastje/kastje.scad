// =====================================================================
//  Kastje voor P2000 print v2.0 (100 x 80 mm): voor Lichtkrant Klein, Groot en de Spreker
//  Printen: PETG, zonder support. Bak met de bodem op het bed, deksel op zijn kop.
//  Maten in mm. x = van links naar rechts, y = van de voedingskant naar de USB-kant.
//  px() en py() rekenen een plek op de print om. Op de print is linksboven (USB) 0,0.
// =====================================================================

/* [Welk deel] */
deel = "alles";   // [alles, bak, deksel, dopjes, open, dicht, controle]

/* [Wanden] */
wand = 2.4;
bodem = 3;
r_hoek = 4;
oor_gat = 4.5;     // ophangogen

/* [Print] */
print_x = 100; print_y = 80; print_dik = 1.6;
print_poot = 5;    // ruimte voor de soldeerkant
boven = 31;        // vrije hoogte boven de print
rand_l = 9; rand_r = 13; rand_usb = 6; rand_jack = 1;

/* [Uitbouw: hier buigen de draden van de voeding] */
uit_x = 54;        // begint hier
uit_d = 24;        // zo diep

/* [Gaten] */
audio_gat = 11.5;  // stekker van de audiokabel
audio_z = 6.6;     // midden van de jack boven de print. PCM5102 op voetjes: 12.6
voed_gat = 12.2;   // DC-chassisdeel, of de voedingskabel van de lichtkrant
zek_gat = 12.6;    // zekeringhouder M12
kabel_gat = 8.5;   // 12V-kabel naar de versterker
relais_gat = 7;    // lamp of zoemer op COM en NO
led_gat = 3.2;
ldr_gat = 5.4;
raam = [27, 18];   // venster boven het OLED van 0,96 inch
klem = 0.15;       // speling van de dopjes, per kant

$fn = 48; e = 0.01;
bx = rand_l + print_x + rand_r;
by = rand_jack + print_y + rand_usb;
hoog = print_poot + print_dik + boven;
H = bodem + hoog;
zp = bodem + print_poot + print_dik;      // bovenkant van de print
function px(x) = rand_l + x;
function py(y) = rand_jack + print_y - y;

pgat   = [[4, 4], [96, 4], [4, 76], [96, 76]];                         // schroefgaten van de print
hoeken = [[4, 4], [4, by - 4], [bx - 4, by - 4], [bx - 4, 4 - uit_d]]; // schroeven van het deksel
sleuf_x = [38, 55.7, 73.6, 87.2];         // I2C, leds en LDR, IN/UIT 1, IN/UIT 2
sleuf_z = zp + 23;
krant_y = py(47.2);                       // linkerwand: kabel naar de lichtkrant
led_x = [px(76), px(84), px(92)];         // LED 1, LED 2, UITGANG AAN
led_y = py(17);
ldr_p = [px(67), py(17)];
raam_p = [px(24.7), py(48.1)];            // midden van het beeld
voed_p = [px(55), zp + 21.5];               // in de wand van de uitbouw: [x, z]
zek_p  = [px(78), zp + 21.5];               // tussen C1 en C5 door. Met C5 (Groot) geen zekeringhouder hier
amp_p  = [px(86.8), zp + 6];
relais_p = [py(36), zp + 7];              // rechterwand: [y, z]
echo(str("Buitenmaat bak ", bx + 2*wand + 28, " x ", by + uit_d + 2*wand, " x ", H, " mm, dicht ", H + bodem, " mm hoog"));

module vorm(m) { offset(m) { square([bx, by]); translate([uit_x, -uit_d]) square([bx - uit_x, by + uit_d]); } }
module blok(m, h, r) { linear_extrude(h) offset(r) offset(-r) vorm(m); }
module gat_y(x, y, z, d) { translate([x, y - wand - 1, z]) rotate([-90, 0, 0]) cylinder(d = d, h = wand + 2); }
module gat_x(x, y, z, d) { translate([x - 1, y, z]) rotate([0, 90, 0]) cylinder(d = d, h = wand + 2); }
module sleufvorm(b, h) { hull() for (s = [-1, 1]) translate([s*(b - h)/2, 0]) circle(d = h); }

module palen() {                          // schroefpalen, vast aan de wand
    intersection() {
        blok(e, bodem + hoog, r_hoek - 1);
        for (p = hoeken) translate([p[0], p[1], bodem - e]) difference() {
            hull() {
                cylinder(d = 8, h = hoog + e);
                translate([p[0] < 20 ? -4 : 0, p[1] < 20 ? -4 : 0, 0]) cube([4, 4, hoog + e]);
            }
            translate([0, 0, hoog - 14]) cylinder(d = 2.6, h = 20);
        }
    }
}

module oren(gaten) {
    for (x = [-wand - 6.5, bx + wand + 6.5], y = [18, 68]) {
        if (gaten) translate([x, y, -1]) cylinder(d = oor_gat, h = 9);
        else hull() {
            translate([x, y, 0]) cylinder(d = 14, h = 4);
            translate([x < 0 ? -wand : bx + wand - 1, y - 11, 0]) cube([1, 22, 4]);
        }
    }
}

module bak() {
    difference() {
        union() { blok(wand, H, r_hoek); oren(false); }
        translate([0, 0, bodem]) blok(0, H, r_hoek - 1);
        oren(true);
        // USB-kant: USB en 4 sleuven voor kabels met stekkertjes
        translate([px(18.7) - 7, by - 1, zp + 7]) cube([14, wand + 2, 12]);
        for (x = sleuf_x) translate([px(x), by + wand + 1, sleuf_z]) rotate([90, 0, 0]) linear_extrude(wand + 2) sleufvorm(11.5, 6);
        // andere kant: audio, voeding, zekering en 12V naar de versterker
        gat_y(px(35), 0, zp + audio_z, audio_gat);
        gat_y(voed_p[0], -uit_d, voed_p[1], voed_gat);
        gat_y(zek_p[0], -uit_d, zek_p[1], zek_gat);
        gat_y(amp_p[0], -uit_d, amp_p[1], kabel_gat);
        // rechts: lamp of zoemer op het relais. Links: lucht
        gat_x(bx, relais_p[0], relais_p[1], relais_gat);
        for (i = [0:5]) translate([-wand - 1, 24 + i*6, bodem + 11]) cube([wand + 2, 2.4, 14]);
        translate([-wand - 1, krant_y, sleuf_z]) rotate([90, 0, 90]) linear_extrude(wand + 2) sleufvorm(14, 6);
    }
    for (g = pgat) translate([px(g[0]), py(g[1]), bodem - e]) difference() {
        cylinder(d1 = 9, d2 = 6.6, h = print_poot + e);
        translate([0, 0, 0.6]) cylinder(d = 2.6, h = 9);
    }
    palen();
    // boogjes voor een tie-wrap in de uitbouw: 5V-kabel en 12V-kabel
    for (x = [voed_p[0] + 1, amp_p[0]]) translate([x, -uit_d + 9, bodem - e]) difference() {
        translate([-6, -2.5, 0]) cube([12, 5, 5]);
        translate([-3, -3, 1.2]) cube([6, 6, 2]);
    }
}

module deksel() {
    difference() {
        union() {
            translate([0, 0, H]) blok(wand, bodem, r_hoek);
            difference() {                // rand die in de bak valt
                translate([0, 0, H - 3]) blok(-0.3, 3 + e, r_hoek - 1);
                translate([0, 0, H - 4]) blok(-1.9, 4 - e, r_hoek - 1);
                for (p = hoeken) translate([p[0], p[1], H - 4]) cube([10, 10, 8 - 2*e], center = true);
            }
        }
        for (p = hoeken) translate([p[0], p[1], H - 5]) {
            cylinder(d = 3.4, h = 20);
            translate([0, 0, 5 + bodem - 1.8]) cylinder(d1 = 3.4, d2 = 7, h = 1.8 + e);
        }
        translate([raam_p[0], raam_p[1], H - 1]) linear_extrude(9) offset(1) square([raam[0] - 2, raam[1] - 2], center = true);
        for (x = led_x) translate([x, led_y, H - 1]) cylinder(d = led_gat, h = 9);
        translate([ldr_p[0], ldr_p[1], H - 1]) cylinder(d = ldr_gat, h = 9);
        for (t = [["1", led_x[0]], ["2", led_x[1]], ["AMP", led_x[2]], ["LDR", ldr_p[0]]])
            translate([t[1], led_y - 5.5, H + bodem - 0.6]) linear_extrude(2) text(t[0], size = 3, halign = "center", valign = "center", font = "DejaVu Sans:style=Bold");
        for (i = [0:7]) translate([px(66) + i*5, py(68), H - 1]) hull() for (y = [0, 18]) translate([0, y, 0]) cylinder(d = 2.2, h = 9, $fn = 20);
    }
}

// Dopjes voor wat je niet gebruikt. De vlakke kop ligt op het bed.
module dop(d) { cylinder(d = d + 3, h = 1.2); cylinder(d = d - 2*klem, h = 1.2 + wand); }
module dopjes() {
    dop(audio_gat);
    translate([18, 0]) dop(voed_gat);
    translate([36, 0]) dop(zek_gat);
    translate([53, 0]) dop(kabel_gat);
    translate([67, 0]) dop(relais_gat);
    translate([78, 0]) dop(ldr_gat);
    for (i = [0:2]) translate([87 + i*8, 0]) dop(led_gat);
    for (i = [0:3]) translate([1 + i*18, 16]) {
        linear_extrude(1.2) sleufvorm(14.5, 9);
        linear_extrude(1.2 + wand) sleufvorm(11.5 - 2*klem, 6 - 2*klem);
    }
    translate([121, 0]) {                 // sleuf van de lichtkrantkabel
        linear_extrude(1.2) sleufvorm(17, 9);
        linear_extrude(1.2 + wand) sleufvorm(14 - 2*klem, 6 - 2*klem);
    }
    translate([91, 21]) {
        linear_extrude(1.2) offset(1) square([raam[0] + 1, raam[1] + 1], center = true);
        linear_extrude(1.2 + bodem) offset(1) square([raam[0] - 2 - 2*klem, raam[1] - 2 - 2*klem], center = true);
    }
}

module onderdelen() {                     // alleen om te bekijken en te controleren
    color("#1f7a45") translate([px(0), py(80), bodem + print_poot + 0.05]) difference() {
        cube([print_x, print_y, print_dik]);
        for (g = pgat) translate([g[0], 80 - g[1], -1]) cylinder(d = 3.2, h = 5);
    }
    module op(x1, y1, x2, y2, h, z = 0.1) { translate([px(x1), py(y2), zp + z]) cube([x2 - x1, y2 - y1, h]); }
    color("#222") op(9.5, 1.5, 28, 24, 5, 8.6);                      // ESP op voetjes
    color("#999") op(14.2, 0, 23.2, 7, 3.4, 11.6);                   // USB-poort
    color("#222") { op(47, 3.2, 66.2, 6, 14); op(69.2, 3.2, 91.6, 6, 14); op(3, 42, 5.8, 52.4, 14); } // stekkertjes
    color("#222") { op(44.5, 50.2, 57.4, 53, 14); op(44.5, 55.8, 57.4, 58.6, 14); }   // I2C
    color("#1f5fc4") op(66.2, 28.2, 86.2, 43.8, 16.5);               // relais
    color("#2a9d4a") { op(89, 28, 99.4, 44, 14); op(70.4, 69.2, 80.8, 79.8, 14); op(51.5, 42.9, 56.7, 45.5, 14); }   // schroefklemmen
    color("#6a2fa0") op(8.5, 62.6, 40.5, 79.3, 1.6, 2.5);            // PCM5102
    color("#222") op(31.3, 67, 38.5, 79.8, 5, 4.1);                  // jack
    color("#1f8a3a") op(60.2, 49.3, 80.2, 60.3, 6, 2.5);             // buck
    color("#333") translate([px(64.4), py(73.5), zp + 0.1]) cylinder(d = 10.5, h = 21);   // C1
    color("#333") translate([px(87.3), py(74), zp + 0.1]) cylinder(d = 10.5, h = 21);     // C5
    color("#222") op(89.6, 63.7, 94.9, 66.3, 14);                 // 5V OK
    color("#333") translate([px(91.3), py(52.75), zp + 0.1]) cylinder(d = 6.5, h = 12);    // C4
    color("#113") op(11.05, 33.6, 38.35, 61.4, 1.6, 11);                 // OLED
    color("#08c") op(13.6, 41.6, 35.8, 54.6, 1.4, 12.6);
    color("#333") translate([px(35), -20, zp + audio_z]) rotate([-90, 0, 0]) cylinder(d = 10.5, h = 21);   // stekker van de audiokabel
    color("#111") translate([voed_p[0], -uit_d, voed_p[1]]) rotate([-90, 0, 0]) cylinder(d = 11.5, h = 22);   // DC-chassisdeel
    color("#111") translate([zek_p[0], -uit_d, zek_p[1]]) rotate([-90, 0, 0]) cylinder(d = 12, h = 40);       // zekeringhouder
}

module deksel_plat() { translate([0, by, H + bodem]) rotate([180, 0, 0]) deksel(); }

if (deel == "alles") {                    // past op 1 bed van 256 x 256 mm
    bak();
    translate([0, by + 10, 0]) deksel_plat();
    translate([bx + 42, -10, 0]) rotate(90) dopjes();
}
else if (deel == "bak") bak();
else if (deel == "deksel") deksel_plat();
else if (deel == "dopjes") dopjes();
else if (deel == "open") { color("#3a3f47") bak(); onderdelen(); color("#3a3f47") translate([0, 0, 42]) deksel(); }
else if (deel == "dicht") { color("#3a3f47") bak(); color("#4a505a") deksel(); }
else if (deel == "controle") intersection() { union() { bak(); deksel(); } onderdelen(); }
