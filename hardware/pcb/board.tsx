// ESP32-S3 TOTP + Weather handheld - main board
// Paste into https://tscircuit.com (new package -> index.tsx) and Run.
// Views: Schematic / PCB / 3D. Export: Gerbers, BOM, Pick-and-place (JLCPCB).
//
// Frame: board center = (0,0), mm. Same numbers as hardware/case/case.scad.
// GPIO map matches firmware (include/display.h + src/main.cpp), plus IO1 = battery sense.

const GND = "net.GND"
const V3 = "net.V3_3"
const VBUS = "net.VBUS"
const BAT = "net.VBAT"
const SYS = "net.VSYS"   // VBUS or battery (power path)
const VSW = "net.VSW"    // after ON/OFF switch

export default () => (
  <board width="100mm" height="48mm" layers={2} placementDrcChecksDisabled>
    {/* placement DRC off: ESP32 antenna keep-out hangs past top edge on purpose */}
    {/* ---------------- mounting holes (M2) ---------------- */}
    <hole name="H1" diameter="2.2mm" pcbX={-46.5} pcbY={20.5} />
    <hole name="H2" diameter="2.2mm" pcbX={46.5} pcbY={20.5} />
    <hole name="H3" diameter="2.2mm" pcbX={-46.5} pcbY={-20.5} />
    <hole name="H4" diameter="2.2mm" pcbX={46.5} pcbY={-20.5} />

    {/* ---------------- MCU: ESP32-S3-WROOM-1-N16R8 ---------------- */}
    {/* Antenna end at top edge (+y). Keep copper/pour out from under antenna. */}
    <chip
      name="U1"
      manufacturerPartNumber="ESP32-S3-WROOM-1-N16R8"
      supplierPartNumbers={{ jlcpcb: ["C2913206"] }}
      footprint="kicad:RF_Module/ESP32-S3-WROOM-1"
      pcbX={40}
      pcbY={11}
      pinLabels={{
        pin1: "GND1", pin2: "V3V3", pin3: "EN",
        pin4: "IO4", pin5: "IO5", pin6: "IO6", pin7: "IO7",
        pin8: "IO15", pin9: "IO16", pin10: "IO17", pin11: "IO18",
        pin12: "IO8", pin13: "IO19", pin14: "IO20", pin15: "IO3",
        pin16: "IO46", pin17: "IO9", pin18: "IO10", pin19: "IO11",
        pin20: "IO12", pin21: "IO13", pin22: "IO14", pin23: "IO21",
        pin24: "IO47", pin25: "IO48", pin26: "IO45", pin27: "IO0",
        pin28: "IO35", pin29: "IO36", pin30: "IO37", pin31: "IO38",
        pin32: "IO39", pin33: "IO40", pin34: "IO41", pin35: "IO42",
        pin36: "RXD0", pin37: "TXD0", pin38: "IO2", pin39: "IO1",
        pin40: "GND2", pin41: "GND3",
      }}
      connections={{
        GND1: GND, GND2: GND, GND3: GND,
        V3V3: V3,
        EN: "net.EN",
        IO0: "net.BOOT",
        IO1: "net.VBAT_SENSE",
        IO4: "net.EPD_BUSY",
        IO6: "net.BTN_MENU",
        IO8: "net.LED",
        IO10: "net.EPD_CS",
        IO11: "net.EPD_MOSI",
        IO12: "net.EPD_SCK",
        IO13: "net.ENC_SW",
        IO15: "net.ENC_B",
        IO16: "net.EPD_DC",
        IO17: "net.EPD_RST",
        IO18: "net.ENC_A",
        IO19: "net.USB_DM",
        IO20: "net.USB_DP",
      }}
    />
    <capacitor name="C1" capacitance="10uF" footprint="0805" pcbX={27} pcbY={2}
      connections={{ pin1: V3, pin2: GND }} />
    <capacitor name="C2" capacitance="100nF" footprint="0402" pcbX={27} pcbY={5}
      connections={{ pin1: V3, pin2: GND }} />

    {/* EN reset RC + RESET button, BOOT button (paperclip holes in case) */}
    <resistor name="R1" resistance="10k" footprint="0402" pcbX={21} pcbY={12}
      connections={{ pin1: V3, pin2: "net.EN" }} />
    <capacitor name="C3" capacitance="1uF" footprint="0402" pcbX={21} pcbY={10}
      connections={{ pin1: "net.EN", pin2: GND }} />
    <pushbutton name="SW_RST" footprint="kicad:Button_Switch_SMD/SW_SPST_B3U-1000P"
      pcbX={24} pcbY={16.5} connections={{ pin1: "net.EN", pin2: GND }} />
    <resistor name="R2" resistance="10k" footprint="0402" pcbX={22} pcbY={-15}
      connections={{ pin1: V3, pin2: "net.BOOT" }} />
    <pushbutton name="SW_BOOT" footprint="kicad:Button_Switch_SMD/SW_SPST_B3U-1000P"
      pcbX={24} pcbY={-19} connections={{ pin1: "net.BOOT", pin2: GND }} />

    {/* ---------------- USB-C (power + native USB flash/serial) ---------------- */}
    <connector
      name="J1"
      manufacturerPartNumber="TYPE-C-31-M-12"
      supplierPartNumbers={{ jlcpcb: ["C165948"] }}
      footprint="kicad:Connector_USB/USB_C_Receptacle_HRO_TYPE-C-31-M-12"
      pcbX={-45}
      pcbY={0}
      pcbRotation={90}
      pinLabels={{
        A1: "GND_A1", B1: "GND_B1", A12: "GND_A12", B12: "GND_B12",
        A4: "VBUS_A4", B4: "VBUS_B4", A9: "VBUS_A9", B9: "VBUS_B9",
        A5: "CC1", B5: "CC2",
        A6: "DP_A", B6: "DP_B", A7: "DM_A", B7: "DM_B",
        A8: "SBU1", B8: "SBU2", S1: "SHIELD",
      }}
      connections={{
        GND_A1: GND, GND_B1: GND, GND_A12: GND, GND_B12: GND,
        VBUS_A4: VBUS, VBUS_B4: VBUS, VBUS_A9: VBUS, VBUS_B9: VBUS,
        CC1: "net.CC1", CC2: "net.CC2",
        DP_A: "net.USB_DP_C", DP_B: "net.USB_DP_C",
        DM_A: "net.USB_DM_C", DM_B: "net.USB_DM_C",
        SHIELD: GND,
      }}
    />
    <resistor name="R3" resistance="5.1k" footprint="0402" pcbX={-40} pcbY={5}
      connections={{ pin1: "net.CC1", pin2: GND }} />
    <resistor name="R4" resistance="5.1k" footprint="0402" pcbX={-40} pcbY={-5}
      connections={{ pin1: "net.CC2", pin2: GND }} />

    {/* USB ESD: USBLC6-2SC6 */}
    <chip
      name="U3"
      manufacturerPartNumber="USBLC6-2SC6"
      supplierPartNumbers={{ jlcpcb: ["C7519"] }}
      footprint="sot23_6"
      pcbX={-38}
      pcbY={0}
      pinLabels={{ pin1: "IO1A", pin2: "GND", pin3: "IO2A", pin4: "IO2B", pin5: "VBUS", pin6: "IO1B" }}
      connections={{
        IO1A: "net.USB_DP_C", IO1B: "net.USB_DP",
        IO2A: "net.USB_DM_C", IO2B: "net.USB_DM",
        GND: GND, VBUS: VBUS,
      }}
    />

    {/* ---------------- LiPo charger: MCP73831 (300mA) ---------------- */}
    <chip
      name="U2"
      manufacturerPartNumber="MCP73831T-2ACI/OT"
      supplierPartNumbers={{ jlcpcb: ["C424093"] }}
      footprint="sot23_5"
      pcbX={-32}
      pcbY={-8}
      pinLabels={{ pin1: "STAT", pin2: "VSS", pin3: "VBAT", pin4: "VDD", pin5: "PROG" }}
      connections={{ STAT: "net.CHG_STAT", VSS: GND, VBAT: BAT, VDD: VBUS, PROG: "net.PROG" }}
    />
    <capacitor name="C4" capacitance="4.7uF" footprint="0603" pcbX={-36} pcbY={-8}
      connections={{ pin1: VBUS, pin2: GND }} />
    <capacitor name="C5" capacitance="4.7uF" footprint="0603" pcbX={-28} pcbY={-8}
      connections={{ pin1: BAT, pin2: GND }} />
    <resistor name="R5" resistance="3.3k" footprint="0402" pcbX={-32} pcbY={-12}
      connections={{ pin1: "net.PROG", pin2: GND }} />
    {/* charge LED: on while charging */}
    <resistor name="R6" resistance="1k" footprint="0402" pcbX={-26} pcbY={-12}
      connections={{ pin1: VBUS, pin2: "net.CHG_LED" }} />
    <led name="D1" color="red" footprint="0603" pcbX={-23} pcbY={-12}
      connections={{ anode: "net.CHG_LED", cathode: "net.CHG_STAT" }} />

    {/* battery connector JST PH 2-pin (pin1 = +) */}
    <connector name="J4" standard="jst_ph" pinCount={2} pcbX={-10} pcbY={-19.5}
      connections={{ pin1: BAT, pin2: GND }} />

    {/* ---------------- power path: USB powers system when plugged ---------------- */}
    <mosfet name="Q2" channelType="p" mosfetMode="enhancement" footprint="sot23"
      manufacturerPartNumber="DMG2305UX" pcbX={-22} pcbY={-6}
      connections={{ gate: VBUS, drain: BAT, source: SYS }} />
    <resistor name="R7" resistance="100k" footprint="0402" pcbX={-22} pcbY={-2}
      connections={{ pin1: VBUS, pin2: GND }} />
    <diode name="D2" schottky footprint="sod123" manufacturerPartNumber="B5819W"
      pcbX={-28} pcbY={-2}
      connections={{ anode: VBUS, cathode: SYS }} />

    {/* ON/OFF slide switch (side actuated, bottom edge) */}
    <switch name="SW_PWR" type="spdt" footprint="kicad:Button_Switch_SMD/SW_SPDT_PCM12"
      pcbX={-30} pcbY={-20.6}
      connections={{ pin2: SYS, pin1: VSW }} />

    {/* ---------------- 3.3V LDO: AP2112K-3.3 (600mA) ---------------- */}
    <chip
      name="U4"
      manufacturerPartNumber="AP2112K-3.3TRG1"
      supplierPartNumbers={{ jlcpcb: ["C51118"] }}
      footprint="sot23_5"
      pcbX={-14}
      pcbY={-8}
      pinLabels={{ pin1: "VIN", pin2: "GND", pin3: "EN", pin4: "NC", pin5: "VOUT" }}
      connections={{ VIN: VSW, GND: GND, EN: VSW, VOUT: V3 }}
    />
    <capacitor name="C6" capacitance="10uF" footprint="0805" pcbX={-18} pcbY={-8}
      connections={{ pin1: VSW, pin2: GND }} />
    <capacitor name="C7" capacitance="22uF" footprint="0805" pcbX={-10} pcbY={-8}
      connections={{ pin1: V3, pin2: GND }} />

    {/* battery sense: VSW/2 -> IO1 (ADC1). No drain when switched off. */}
    <resistor name="R8" resistance="100k" footprint="0402" pcbX={-6} pcbY={-12}
      connections={{ pin1: VSW, pin2: "net.VBAT_SENSE" }} />
    <resistor name="R9" resistance="100k" footprint="0402" pcbX={-3} pcbY={-12}
      connections={{ pin1: "net.VBAT_SENSE", pin2: GND }} />
    <capacitor name="C8" capacitance="100nF" footprint="0402" pcbX={0} pcbY={-12}
      connections={{ pin1: "net.VBAT_SENSE", pin2: GND }} />

    {/* ---------------- E-paper: DEPG0213BN bare panel, 24-pin 0.5mm FPC ---------------- */}
    {/* Panel sits on 3.8mm spacer above the parts under it. FPC folds back to J2. */}
    {/* Check contact side (top/bottom) of the FPC connector vs your panel tail. */}
    <connector
      name="J2"
      footprint="fpc24_p0.5mm"
      pcbX={17}
      pcbY={1}
      pcbRotation={90}
      pinLabels={{
        pin1: "NC1", pin2: "GDR", pin3: "RESE", pin4: "NC4", pin5: "NC5",
        pin6: "TSCL", pin7: "TSDA", pin8: "BS1", pin9: "BUSY", pin10: "RES",
        pin11: "DC", pin12: "CS", pin13: "SCL", pin14: "SDA", pin15: "VDDIO",
        pin16: "VCI", pin17: "VSS", pin18: "VDD", pin19: "VPP", pin20: "VSH",
        pin21: "PREVGH", pin22: "VSL", pin23: "PREVGL", pin24: "VCOM",
      }}
      connections={{
        GDR: "net.EPD_GDR", RESE: "net.EPD_RESE",
        BS1: GND, VSS: GND,
        BUSY: "net.EPD_BUSY", RES: "net.EPD_RST", DC: "net.EPD_DC", CS: "net.EPD_CS",
        SCL: "net.EPD_SCK", SDA: "net.EPD_MOSI",
        VDDIO: V3, VCI: V3,
        VDD: "net.EPD_VDD", VPP: "net.EPD_VPP", VSH: "net.EPD_VSH", VSL: "net.EPD_VSL",
        PREVGH: "net.EPD_PREVGH", PREVGL: "net.EPD_PREVGL", VCOM: "net.EPD_VCOM",
      }}
    />
    {/* panel decoupling (1uF each; PREVGH/PREVGL/VSH/VSL/VCOM need 25V rating) */}
    <capacitor name="C10" capacitance="1uF" footprint="0603" pcbX={10} pcbY={10}
      connections={{ pin1: V3, pin2: GND }} />
    <capacitor name="C11" capacitance="1uF" footprint="0603" pcbX={10} pcbY={8}
      connections={{ pin1: "net.EPD_VDD", pin2: GND }} />
    <capacitor name="C12" capacitance="1uF" footprint="0603" pcbX={10} pcbY={6}
      connections={{ pin1: "net.EPD_VPP", pin2: GND }} />
    <capacitor name="C13" capacitance="1uF" footprint="0603" pcbX={10} pcbY={4}
      connections={{ pin1: "net.EPD_VSH", pin2: GND }} />
    <capacitor name="C14" capacitance="1uF" footprint="0603" pcbX={10} pcbY={2}
      connections={{ pin1: "net.EPD_PREVGH", pin2: GND }} />
    <capacitor name="C15" capacitance="1uF" footprint="0603" pcbX={10} pcbY={0}
      connections={{ pin1: "net.EPD_VSL", pin2: GND }} />
    <capacitor name="C16" capacitance="1uF" footprint="0603" pcbX={10} pcbY={-2}
      connections={{ pin1: "net.EPD_PREVGL", pin2: GND }} />
    <capacitor name="C17" capacitance="1uF" footprint="0603" pcbX={10} pcbY={-4}
      connections={{ pin1: "net.EPD_VCOM", pin2: GND }} />

    {/* gate-drive boost (Good Display / SSD1680 reference circuit) */}
    <inductor name="L1" inductance="10uH" footprint="1206" pcbX={4} pcbY={-6}
      connections={{ pin1: V3, pin2: "net.EPD_SW" }} />
    <mosfet name="Q1" channelType="n" mosfetMode="enhancement" footprint="sot23"
      manufacturerPartNumber="AO3400A" pcbX={4} pcbY={-10}
      connections={{ gate: "net.EPD_GDR", drain: "net.EPD_SW", source: "net.EPD_RESE" }} />
    <resistor name="R10" resistance="2.2" footprint="0603" pcbX={8} pcbY={-10}
      connections={{ pin1: "net.EPD_RESE", pin2: GND }} />
    <capacitor name="C18" capacitance="1uF" footprint="0603" pcbX={0} pcbY={-6}
      connections={{ pin1: "net.EPD_SW", pin2: "net.EPD_X" }} />
    <diode name="D3" schottky footprint="sod123" manufacturerPartNumber="MBR0530"
      pcbX={0} pcbY={-2} connections={{ anode: "net.EPD_SW", cathode: "net.EPD_PREVGH" }} />
    <diode name="D4" schottky footprint="sod123" manufacturerPartNumber="MBR0530"
      pcbX={0} pcbY={2} connections={{ anode: "net.EPD_X", cathode: GND }} />
    <diode name="D5" schottky footprint="sod123" manufacturerPartNumber="MBR0530"
      pcbX={0} pcbY={6} connections={{ anode: "net.EPD_PREVGL", cathode: "net.EPD_X" }} />

    {/* ---------------- controls ---------------- */}
    {/* EC11 rotary encoder with push, 15mm shaft */}
    <chip
      name="ENC1"
      manufacturerPartNumber="EC11E15244G1"
      pcbX={34}
      pcbY={-14}
      pinLabels={{ pin1: "A", pin2: "C", pin3: "B", pin4: "S1", pin5: "S2", pin6: "MP1", pin7: "MP2" }}
      connections={{ A: "net.ENC_A", B: "net.ENC_B", C: GND, S1: "net.ENC_SW", S2: GND, MP1: GND, MP2: GND }}
      footprint={
        <footprint>
          {/* EC11 vertical, top view: A-C-B row on top, switch pins bottom, lugs on sides */}
          <platedhole portHints={["pin1"]} pcbX="-2.5mm" pcbY="7.5mm" shape="circle" holeDiameter="1.0mm" outerDiameter="1.8mm" />
          <platedhole portHints={["pin2"]} pcbX="0mm" pcbY="7.5mm" shape="circle" holeDiameter="1.0mm" outerDiameter="1.8mm" />
          <platedhole portHints={["pin3"]} pcbX="2.5mm" pcbY="7.5mm" shape="circle" holeDiameter="1.0mm" outerDiameter="1.8mm" />
          <platedhole portHints={["pin4"]} pcbX="-2.5mm" pcbY="-7mm" shape="circle" holeDiameter="1.0mm" outerDiameter="1.8mm" />
          <platedhole portHints={["pin5"]} pcbX="2.5mm" pcbY="-7mm" shape="circle" holeDiameter="1.0mm" outerDiameter="1.8mm" />
          <platedhole portHints={["pin6"]} pcbX="-5.7mm" pcbY="0mm" shape="pill" holeWidth="1.0mm" holeHeight="2.2mm" outerWidth="1.6mm" outerHeight="2.8mm" />
          <platedhole portHints={["pin7"]} pcbX="5.7mm" pcbY="0mm" shape="pill" holeWidth="1.0mm" holeHeight="2.2mm" outerWidth="1.6mm" outerHeight="2.8mm" />
        </footprint>
      }
    />
    <resistor name="R11" resistance="10k" footprint="0402" pcbX={25} pcbY={-8}
      connections={{ pin1: V3, pin2: "net.ENC_A" }} />
    <resistor name="R12" resistance="10k" footprint="0402" pcbX={25} pcbY={-10}
      connections={{ pin1: V3, pin2: "net.ENC_B" }} />
    <capacitor name="C20" capacitance="10nF" footprint="0402" pcbX={25} pcbY={-12}
      connections={{ pin1: "net.ENC_A", pin2: GND }} />
    <capacitor name="C21" capacitance="10nF" footprint="0402" pcbX={25} pcbY={-14}
      connections={{ pin1: "net.ENC_B", pin2: GND }} />

    {/* MENU button (6x6, 7.3mm tall) - firmware uses INPUT_PULLUP */}
    <pushbutton name="SW_MENU" footprint="pushbutton" pcbX={46} pcbY={-14}
      connections={{ pin1: "net.BTN_MENU", pin3: GND }} />

    {/* status LED (TOTP about to expire) */}
    <resistor name="R13" resistance="1k" footprint="0402" pcbX={42} pcbY={-5}
      connections={{ pin1: "net.LED", pin2: "net.LED_A" }} />
    <led name="D6" color="white" footprint="0603" pcbX={46} pcbY={-5}
      connections={{ anode: "net.LED_A", cathode: GND }} />
  </board>
)
