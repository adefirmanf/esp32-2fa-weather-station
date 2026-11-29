// ESP32-S3 TOTP + Weather handheld - 2 part case
// Paste into https://ochafik.com/openscad2  -> Render (F6) -> Export STL
// Set PART below to "top", "bottom", "knob", "both" (print layout) or "assembly" (preview)
//
// Frame: board center = (0,0). Same numbers as hardware/pcb/board.tsx.
// Print: PLA or PETG, 0.2mm layer, no supports. Top shell prints face down.

PART = "assembly";

$fn = 48;

// ---------- board ----------
pcb_w = 100;  pcb_h = 48;  pcb_t = 1.6;  pcb_r = 4;
hole_x = 46.5; hole_y = 20.5;      // M2 holes, 4 corners (+/-)

// ---------- case ----------
wall  = 2.0;
gap   = 0.4;                       // pcb to wall clearance
out_w = pcb_w + 2*(wall+gap);
out_h = pcb_h + 2*(wall+gap);
out_r = 7;
floor_t = 1.6;
batt_space = 6.0;                  // 503040 LiPo (5mm) + foam
z_pcb_bot = floor_t + batt_space;  // 7.6
z_pcb_top = z_pcb_bot + pcb_t;     // 9.2  <- split line
panel_lift = 3.8;                  // spacer under e-paper (parts live under it)
panel_t = 1.0;
top_skin = 1.6;
z_top = z_pcb_top + panel_lift + panel_t + top_skin;   // 15.6
chamfer = 1.2;

// ---------- e-paper DEPG0213BN (landscape) ----------
panel_len = 59.2;  panel_wid = 29.2;
panel_cx = -16.4;  panel_cy = 1.0;
aa_len = 48.6;     aa_wid = 23.8;  // active area
aa_shift = -1.7;                   // active area sits away from FPC (FPC on +x side)
win_margin = 0.6;

// ---------- controls (must match PCB) ----------
enc   = [34, -14];  enc_hole = 7.6;   // EC11, 6mm D shaft, 15mm shaft length
btn   = [46, -14];  btn_hole = 4.4;   // 6x6x7.3 tact switch, 3.5mm plunger
led   = [46, -5];   led_hole = 3.2;   // 0603 LED + printed/clear light pipe
boot  = [24, -19];  rst = [24, 16.5];  pin_hole = 1.8;   // paperclip holes
usb_y = 0;                            // USB-C on left wall (-x)
sw_x  = -30;                          // slide switch on bottom wall (-y)

// ---------- helpers ----------
module rrect(w, h, r) {
  hull() for (sx=[-1,1], sy=[-1,1])
    translate([sx*(w/2-r), sy*(h/2-r)]) circle(r=r);
}
module rbox(w, h, r, z) linear_extrude(z) rrect(w, h, r);

// main body with chamfered top edge
module body_shape() {
  hull() {
    rbox(out_w, out_h, out_r, z_top - chamfer);
    translate([0,0,z_top - chamfer])
      rbox(out_w - 2*chamfer, out_h - 2*chamfer, out_r - chamfer, chamfer);
  }
}

module inner_cavity() {
  translate([0,0,floor_t]) rbox(out_w-2*wall, out_h-2*wall, out_r-wall, z_top - floor_t - top_skin);
}

// lanyard loop, top-right corner
module lanyard_add() {
  translate([out_w/2 - 6, out_h/2 - 6, z_top - 6]) cylinder(d=9, h=6);
}
module lanyard_cut() {
  translate([out_w/2 - 4.2, out_h/2 - 4.2, -1]) cylinder(d=3, h=z_top+2);
}

module cutouts() {
  // screen window, with 45deg bevel to the top surface
  wx = aa_len + 2*win_margin;  wy = aa_wid + 2*win_margin;
  translate([panel_cx + aa_shift, panel_cy, z_top - top_skin - 0.01])
    hull() {
      rbox(wx, wy, 1, 0.01);
      translate([0,0,top_skin]) rbox(wx + 2*top_skin, wy + 2*top_skin, 1 + top_skin, 0.03);
    }
  // panel pocket (panel + 0.3 clearance), held from above by window lip
  translate([panel_cx, panel_cy, z_pcb_top])
    rbox(panel_len + 0.6, panel_wid + 0.6, 0.8, panel_lift + panel_t + 0.01);

  // knob, button, LED, pinholes
  translate([enc[0], enc[1], 0]) cylinder(d=enc_hole, h=50);
  translate([btn[0], btn[1], 0]) cylinder(d=btn_hole, h=50);
  translate([led[0], led[1], 0]) cylinder(d=led_hole, h=50);
  for (p=[boot, rst]) translate([p[0], p[1], 0]) cylinder(d=pin_hole, h=50);

  // USB-C (left wall), centered on receptacle above pcb
  translate([-out_w/2 - 1, usb_y, z_pcb_top + 1.6])
    rotate([0,90,0]) linear_extrude(wall + 3) rrect(4.2, 9.8, 1.6);

  // slide switch slot (bottom wall)
  translate([sw_x, -out_h/2 - 1, z_pcb_top + 1.0])
    rotate([-90,0,0]) linear_extrude(wall + 3) rrect(7.5, 3.2, 0.8);

  // screws: clearance through floor + countersink, pilot into top
  for (sx=[-1,1], sy=[-1,1]) translate([sx*hole_x, sy*hole_y, 0]) {
    translate([0,0,-1]) cylinder(d=2.4, h=z_pcb_top + 1);       // M2 clearance
    translate([0,0,-0.01]) cylinder(d1=4.4, d2=2.4, h=1.0);     // countersink
    cylinder(d=1.7, h=z_top - 1.0);                              // pilot in top boss
  }
}

module bosses() {
  for (sx=[-1,1], sy=[-1,1]) translate([sx*hole_x, sy*hole_y, 0]) {
    cylinder(d=5, h=z_pcb_bot);                                  // bottom post
    translate([0,0,z_pcb_top]) cylinder(d=5, h=z_top - z_pcb_top); // top post
  }
  // PCB support ribs along long walls
  for (sy=[-1,1]) translate([-30, sy*(pcb_h/2 - 0.8) - 0.8, 0]) cube([60, 1.6, z_pcb_bot]);
}

// grip texture on the right back (original styling: 5 shallow grooves)
module grip_cut() {
  for (i=[0:4]) translate([22 + i*6, -out_h/2 + 6, -0.01]) rbox(2.2, out_h - 12, 1.1, 0.6);
}

module whole() {
  difference() {
    union() {
      difference() { body_shape(); inner_cavity(); }
      bosses();
      lanyard_add();
      // raised ring around knob
      translate([enc[0], enc[1], z_top - 0.01]) difference() {
        cylinder(d=enc_hole + 5, h=0.8); translate([0,0,-1]) cylinder(d=enc_hole, h=3);
      }
    }
    cutouts();
    lanyard_cut();
    grip_cut();
  }
}

module split_box(lo, hi) translate([-out_w, -out_h, lo]) cube([2*out_w, 2*out_h, hi-lo]);

module bottom_shell() intersection() { whole(); split_box(-1, z_pcb_bot); }
module top_shell()    intersection() { whole(); split_box(z_pcb_top, z_top + 2); }

// knob for 6mm D-shaft (D flat 4.5mm)
module knob() {
  difference() {
    union() {
      cylinder(d=14, h=7);
      for (a=[0:20:359]) rotate(a) translate([7,0,0]) cylinder(d=1.2, h=7, $fn=12);
    }
    translate([0,0,1.2]) intersection() {
      cylinder(d=6.15, h=10);
      translate([-3.1, -3.1, 0]) cube([6.2, 4.6, 10]);          // flat at 4.5mm
    }
    translate([0,0,6.4]) cylinder(d=10, h=1);   // top dish
  }
}

// ---------- output ----------
if (PART == "top")      translate([0,0,z_top]) rotate([180,0,0]) top_shell();
if (PART == "bottom")   bottom_shell();
if (PART == "knob")     knob();
if (PART == "both") {
  bottom_shell();
  translate([0, out_h + 8, z_top]) rotate([180,0,0]) top_shell();
  translate([out_w/2 + 14, 0, 0]) knob();
}
if (PART == "assembly") {
  color("#3a3f44") bottom_shell();
  color("#2a7d8c") translate([0,0,z_pcb_bot]) linear_extrude(pcb_t) rrect(pcb_w, pcb_h, pcb_r);
  color("#eeeeee") translate([panel_cx, panel_cy, z_pcb_top + panel_lift]) rbox(panel_len, panel_wid, 0.5, panel_t);
  color("#dcdcd2", 0.85) translate([0,0,0.3]) top_shell();
  color("#222") translate([enc[0], enc[1], z_top + 1.5]) knob();
}
