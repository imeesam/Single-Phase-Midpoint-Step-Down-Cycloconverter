# Single-Phase Midpoint Step-Down Cycloconverter

This project documents the design, simulation, and a small hardware prototype for a single-phase midpoint cycloconverter intended to produce a nominal **25 Hz AC output from a 50 Hz input**. The report describes a center-tapped transformer and four SCRs, compares firing-angle and load cases, and includes an Arduino zero-crossing-trigger example.

> **Scope:** This repository contains the two project reports, figures extracted from the Word report, and a standalone `.ino` transcription of the report's Arduino listing. It does not contain a Simulink model (`.slx`), complete component values for the output filter, or measurement data files. Reported outcomes below are attributed to the supplied report, not independently reproduced here.

## Repository Layout

```text
SNS/
|-- README.md
|-- firmware/
|   `-- cycloconverter_controller.ino
`-- docs/
    |-- images/
    |   |-- hardware-prototype.png
    |   |-- midpoint-cycloconverter-simulink-schematic.png
    |   |-- reported-output-waveform.png
    |   |-- firing-angle-30-degrees.png
    |   |-- firing-angle-60-degrees.png
    |   |-- firing-angle-90-degrees.png
    |   |-- resistive-load-waveform.png
    |   `-- rc-load-waveform.png
    `-- reports/
        |-- cycloconverter-project-report.docx
        `-- cycloconverter-project-report.pdf
```

The figures in `docs/images/` were extracted from the supplied DOCX for direct use in this README. The PDF and DOCX reports are retained as source documents.

## System Overview

A cycloconverter synthesizes a lower-frequency AC output directly from an AC source by controlling which portions of the source waveform reach the load. Unlike a rectifier/inverter frequency converter, the described topology has no intermediate DC link.

The report proposes a **single-phase midpoint topology**:

- A center-tapped transformer supplies the two secondary halves.
- Four BT151 SCRs are arranged as controlled paths for the positive and negative output portions.
- Zero-crossing events provide timing references to an Arduino Uno.
- An R-L load approximates an inductive load; an LC filter is proposed to reduce output ripple and harmonics.

### Reported design parameters

| Parameter | Value in report | Notes |
| --- | ---: | --- |
| Input frequency | 50 Hz | Nominal source frequency |
| Target output frequency | 25 Hz | Half the input frequency |
| Topology | Single-phase midpoint | Center-tapped transformer and four SCRs |
| SCR type/rating | BT151, 800 V, 7.5 A | Report-stated rating; verify the exact manufacturer/device variant |
| Controller | Arduino Uno | Zero-cross input and two gate-control outputs |
| Zero-cross input | D2 | `zeroCrossPin` in the report's sketch |
| Positive/negative gate outputs | D8 / D9 | `scrPos` / `scrNeg` in the report's sketch |
| Example resistive load | 100 Ω | Series R-L load is also described |
| Inductance and LC filter values | Not specified | Required to reproduce the reported simulation |
| Proposed SCR snubber | 330 Ω + 0.1 µF per SCR | Report-stated values; implementation and ratings are not documented |

## Frequency and Firing Logic

For a 50 Hz source, the input period is:

```text
T_in = 1 / 50 Hz = 20 ms
```

There are two zero crossings per input cycle, so zero-cross events nominally occur every 10 ms. A 25 Hz output has a 40 ms period. The embedded sketch increments a zero-cross counter and selects a gate output at counter values congruent to 0 or 2 modulo 4:

```cpp
if (zcCount % 4 == 0) {
    fireGate(scrPos);
} else if (zcCount % 4 == 2) {
    fireGate(scrNeg);
}
```

That selection pattern places the two different gate events 20 ms apart and repeats each selected polarity every 40 ms, consistent with the report's intended 25 Hz full-cycle repetition. The report's scope screenshot displays a cursor-derived frequency of approximately **24.912 Hz**. This is a value shown in the supplied figure, not a new measurement made for this README.

The report also describes the firing angles as 0° and 180°. The Arduino listing does not calculate a phase delay: it chooses events from a zero-cross count and emits a fixed 2 ms gate pulse. Treat these as separate descriptions of the proposed timing strategy; the exact relationship between the simulation pulse generators, SCR pairs, and physical gate signals should be confirmed against the original model and circuit before hardware use.

## Report Figures

### Hardware and simulation schematic

![Hardware prototype shown in the report](docs/images/hardware-prototype.png)

*Figure extracted from the report's hardware section. Component wiring, isolation, and protection details are not fully established by this photograph.*

![Midpoint cycloconverter Simulink schematic](docs/images/midpoint-cycloconverter-simulink-schematic.png)

*The report schematic labels a center-tapped transformer, four thyristors, pulse generators, RLC branches, voltage measurement, and scopes.*

### Reported waveform and firing-angle study

![Reported output waveform with scope frequency cursor](docs/images/reported-output-waveform.png)

*The screenshot's scope cursor indicates approximately 24.912 Hz. It is included as reported evidence and has not been independently re-simulated.*

<p>
  <img src="docs/images/firing-angle-30-degrees.png" alt="Output waveform at 30 degree firing angle" width="32%">
  <img src="docs/images/firing-angle-60-degrees.png" alt="Output waveform at 60 degree firing angle" width="32%">
  <img src="docs/images/firing-angle-90-degrees.png" alt="Output waveform at 90 degree firing angle" width="32%">
</p>

*The report uses these screenshots to illustrate changes in output waveform with firing angle. It does not provide a numerical RMS-voltage table for these three cases.*

### Load-condition screenshots

<p>
  <img src="docs/images/resistive-load-waveform.png" alt="Reported waveform under resistive load" width="49%">
  <img src="docs/images/rc-load-waveform.png" alt="Reported waveform under RC load" width="49%">
</p>

The report labels these cases as resistive-load and R-C-load responses. It separately discusses an R-L load and an LC output filter; the screenshots should not be interpreted as measured motor-load performance.

## Arduino Listing in the Report

The Arduino listing from PDF pages 6-7 is available as [`firmware/cycloconverter_controller.ino`](firmware/cycloconverter_controller.ino). The file is a direct transcription of the report's sketch; it has not been hardware-tested or independently validated. It uses:

1. D2 as the zero-cross detector input.
2. D8 and D9 as positive/negative SCR gate control pins.
3. A rising-edge interrupt to increment `zcCount`.
4. A modulo-four event selection in `loop()`.
5. A fixed 2 ms HIGH pulse in `fireGate()`.

Before treating it as deployable firmware, review interrupt-to-main-loop synchronization, missed-event behavior, pulse timing, gate-driver requirements, and zero-cross detector polarity. In particular, `zcCount` is modified in the interrupt service routine and read in the main loop, while `triggerNow` is a one-bit event flag; the listing does not protect against inconsistent reads or overwritten events. The `delay(2)` pulse is generated in the main loop, not at a precisely scheduled phase angle. It should not be assumed to provide phase-angle control or hardware fault protection as written.

## Evidence, Assumptions, and Reproducibility

The descriptions and values in this README are drawn from the supplied PDF report. PDF page references below make the evidence trail explicit; extracted images are from the accompanying DOCX.

| Claim or artifact | Source location |
| --- | --- |
| 50 Hz input, 25 Hz target, SCR/Arduino strategy, load and filter descriptions | PDF, pp. 1–3 |
| Simulink circuit and the reported output waveform | PDF, pp. 3–4 |
| Firing-angle and load-condition comparisons | PDF, pp. 4–6 |
| Arduino zero-crossing code listing | PDF, pp. 6–7 |
| Practical demonstration cases and conclusion | PDF, p. 8 |

### What the reports state

- The objective is conversion from 50 Hz to 25 Hz.
- The simulation uses a midpoint cycloconverter with four SCRs and a center-tapped transformer.
- The hardware section identifies BT151 SCRs and an Arduino Uno.
- The load/filter section specifies a 100 Ω resistance, an unspecified inductance, and an LC filter.
- The report describes snubbers of 330 Ω and 0.1 µF across each SCR.
- The output waveform section reports a 25 Hz output and reduced ripple after filtering.
- The practical test table describes resistive, motor, no-load, and filtered cases.

### What is not supplied or independently established

- The native Simulink model and its exact block parameters.
- Transformer secondary voltage, transformer ratings, SCR wiring details, gate-current limits, and full filter values.
- Raw scope or simulation data to calculate RMS voltage, THD, harmonic spectrum, efficiency, or thermal margins.
- A complete standalone firmware project beyond the transcribed example, or a documented gate-driver schematic.
- Reproduced tests confirming that the claimed 25 Hz output, filtering, and thermal behavior match the physical hardware.

For a reproducible study, include the Simulink model, complete parameter set, source and load definitions, firing-pulse configuration, and exported time-series data alongside the reports.

## Safety

This is a power-electronics project involving AC and potentially hazardous stored energy. The supplied report and prototype photograph do not establish that the hardware is isolated or safe to energize.

- Do not connect an Arduino or other low-voltage electronics directly to mains-referenced zero-cross or SCR gate circuits.
- Use appropriately rated isolation for sensing and gate drive, correctly rated fusing, enclosures, clearances, and discharge paths.
- Verify SCR, transformer, snubber, load, and filter ratings for the actual voltage, current, surge, and thermal conditions.
- Have the design reviewed and tested by a qualified power-electronics supervisor before applying hazardous voltages.

## Source Documents

- [Project report (PDF)](docs/reports/cycloconverter-project-report.pdf)
- [Project report (editable DOCX)](docs/reports/cycloconverter-project-report.docx)
