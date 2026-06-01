# Photon Attenuation Properties of Modifiable Materials at Various Filler Loadings
A Geant4 Monte Carlo simulation of narrow photon beam attenuation through a shield slab at varying filler loadings (wt.%), from which radiation shielding properties are obtained. Simulation results were compared to EpiXS (EPICS2017 phototomic library), as well as published experimental and Geant4 studies with strong agreement. 

## Background 

When photons travel through matter, they transfer energy to atoms through a set of energy-dependent interaction processes. The type of interaction that predominates depends largely on the photon energy and the atomic composition of the absorbing material. At low photon energies, coherent scattering and the photoelectric effect are most significant, whereas Compton scattering becomes dominant at intermediate energies. When photon energies exceed 1.022 MeV, pair production can occur, and at energies typically above 10 MeV, photodisintegration may also take place (Attix, 1986; Gibbons, 2014; Knoll, 2010). Collectively, these interactions attenuate the primary photon beam through absorption, scattering, or conversion of photon energy into matter, causing the transmitted intensity to decrease exponentially with penetration depth according to the Beer–Lambert law:

$$ I = I_{0}e^{-\mu x}$$

where $\mu$ is the linear attenuation coefficient, which describes the probability of attenuation per unit path length in a material. A related quantity is the mass attenuation coefficient, $\mu/\rho$, obtained by normalizing the linear attenuation coefficient to the material density, $\rho$. According to Gibbons (2014), the mass attenuation coefficient is considered a more fundamental parameter because removing the density dependence isolates the effect of atomic composition on photon interactions. Consequently, it is particularly useful for comparing the intrinsic attenuation properties of different materials regardless of their physical density, packing, or fabrication conditions.

In shielding materials, attenuation behavior reflects the combined contribution of all the constituent elements of the shield. Incorporating fillers and varying their loading fraction (wt.%) alter both the effective atomic composition and the bulk density of the material, thereby influencing the linear attenuation coefficient (LAC) and mass attenuation coefficient (MAC), as well as its effective atomic number, and other shielding parameters such as the half-value layer (HVL), tenth-value layer (TVL), and mean free path (MFP).

Exposure to these concepts during my undergraduate coursework inspired me to pursue this personal project on photon attenuation and radiation shielding materials. In particular, this project was motivated by my interest in exploring the potential of cost-effective, locally available, and recycled materials as fillers for enhancing shielding performance of materials while promoting sustainability. 

## Simulation Setup

The simulation occurs in a vacuum-filled world volume (20 × 20 × 40 cm) with a monoenergetic pencil beam originating at z = −15 cm, directed along the +z axis toward a shield centered at the origin. Default values for the beam, shield thickness, and filler fraction are `1000 keV`, `2 cm`, and `0 wt.%`, respectively. A sample run was performed using these default parameters with 100 particles. Figure 1 presents the X–Y projection of the simulation, while Figure 2 shows an oblique view of the same event. In both figures, green tracks represent photon trajectories, and red tracks represent secondary electron paths generated through photon interactions within the shield material.

In narrow beam geometry, collimation ensures that only uncollided photons reach the detector, minimizing scattered radiation contributions and allowing the measured attenuation to more closely reflect true exponential behavior (Attix, 1986). This condition was enforced by two lead collimators. Each collimator is a 10 × 10 × 5 cm block with a 0.25 cm aperture placed 1 cm before and after the shield. A cylindrical air-filled sensitive detector (r = 0.25 cm, thickness = 5 mm) was positioned 2 cm downstream of the exit collimator. 

Physics of the simulation is handled by the `G4EmStandardPhysics_option4`. According to the Geant4 documentation, it handles the aforementioned photon interactions in the background section, and is best for low-energy applications. The `Shielding` physics list may also be used,   but according to the Geant4 Guide for Physics Lists, it is optimized for deep shielding and neutron transport simulations. Although `Shielding` includes the standard EM package, I believe EM Opt4 is already enough for the scope of this project. 

<div align="center">
  
<strong> Figure 1. X-Y view of the simulation geometry </strong>

  <img width="577" height="553" alt="image" src="https://github.com/user-attachments/assets/0c49e056-0262-41b1-8acf-b7563ab5c337" />

<br>

<br> 

<strong> Figure 2. Oblique view of the simulation geometry </strong>

  <img width="577" height="553" alt="image" src="https://github.com/user-attachments/assets/7be454c2-894a-4119-ab4b-fe93e88e75b7" />

</div>
 
### Material Model
The shield was modeled as a two-component mixture defined by elemental weight fractions, with the elemental compositions of the base and filler materials combined proportionally. The density of the resulting composite material was calculated using the rule of mixtures for mass fractions (Alavian & Tavakoli-Anbaran, 2019):

$$\rho_\text{shield} = \frac{1}{\dfrac{1-f}{\rho_\text{base}} + \dfrac{f}{\rho_\text{filler}}} \\ $$

> Sidenote: Although the Geant4 NIST Materials database already has `G4_CALCIUM_CARBONATE`, I decided to build the material from scratch to better understand how custom materials are defined in Geant4 and to keep the elemental composition explicit within the simulation code. Defining materials from scratch is especially useful when users want to simulate materials with natural impurities or other non-standard compositions that are not available in the default G4 database. Regardless, users can still use the built-in G4 NIST materials in defining their shield in `DetectorConstruction.cc`.
>
> Another sidenote: The default shielding material in this simulation is `G4_CONCRETE` with calcium carbonate filler, inspired by the absurd amount of mussel shells I end up with after cooking *adobong tahong* (absolute banger of a dish btw) for my family. These shells are mostly calcium carbonate, a material widely used in construction and studied for its potential in radiation shielding (Guo et at., 2024; Labrador et al., 2024; Yilmaz, 2024)  

<div align="center">

| Default material| Density (g/cm2) |
|:----------------:|:-------------:| 
|`G4_CONCRETE`| 2.3| 
|Calcium carbonate| 2.8 | 

</div>

### Assumptions and Limitations

1. Narrow beam geometry discriminates against all scattered photons and secondary particles via collimation, effectively excluding photon buildup.
2. The composite shielding material is modeled as a homogeneous mixture. Microstructure, porosity, filler particle size, and interfacial effects are not simulated, and may influence attenuation properties in real fabricated composites. Mixture density also assumes ideal mixing by mass fraction. 
4. Mixture density also assumes ideal mixing by mass fraction, which may lead to deviations from real-world mixtures. 
5. Neutron transport and interactions are outside the scope of this simulation.
6. Photon energies do not exceed 10 MeV. Photodisintegration is not included in the `G4EmStandardPhysics_option4` physics list. 

## Installation
Make sure that the system you're currently running has the following:
- [Geant4](https://geant4.web.cern.ch/) (with OpenGL/Qt drivers)
- CMake >= 3.16
- C++ compiler 

If you have git, clone the repo:
```bash
git clone https://github.com/aroentgen/g4-rs-mat
```

To install:  
```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Runtime Commands

After launching the executable file, users can input commands through the Geant4 console. Shield parameters can be changed via macro commands without recompiling. Here's a list of useful commands: 
```
/run/beamOn <N>                 # Run a simulation; Fire N number of primaries.   
/gps/energy <E> <unit>          # Change beam energy (ex. /gps/energy 100 keV)
/shield/filler <fraction>       # Set filler mass fraction (0.0 to 1.0)
/shield/thickness <value> cm    # Set shield thickness (max: 20 cm)
```
 
For batch runs, a macro file can be used to sweep across desired variables. Below is a sample `.mac` file to sweep filler loadings from 0% to 50% with 1 cm shield thickness at 500 keV:
 
<strong>sweep.mac</strong>
```
/run/initialize
/gps/energy 500 keV
/shield/thickness 1. cm
 
/shield/filler 0.0
/run/beamOn 1000000
 
/shield/filler 0.1
/run/beamOn 1000000
 
/shield/filler 0.2
/run/beamOn 1000000
 
/shield/filler 0.5
/run/beamOn 1000000
```
 
## Building materials
To use different base or filler materials, edit `DetectorConstruction.hh` and `DetectorConstruction.cc`:
 
**`BuildShieldingMaterial()`** defines the elemental composition and mixing logic of the shield. The default is a concrete (`G4_CONCRETE`) base with a calcium carbonate filler.
 
To change the base and filler material's density, change the following:

```cpp
// DetectorConstruction.hh:
static constexpr G4double baseDensity = 2.30 * CLHEP::g / CLHEP::cm3;
static constexpr G4double fillerDensity = 2.80 * CLHEP::g / CLHEP::cm3;
```
To replace the filler with another material (ex. BaSO4):

```cpp
// DetectorConstruction.hh:
static constexpr G4double fillerDensity = 4.48 * CLHEP::g / CLHEP::cm3;

// DetectorConstruction.cc, inside BuildShieldingMaterial():
if (!fillerMaterial) {
    fillerMaterial = new G4Material("Filler", fillerDensity, 3, kStateSolid);
    fillerMaterial->AddElement(nist->FindOrBuildElement("Ba"), 0.587622); // wt fractions must sum to 1.0
    fillerMaterial->AddElement(nist->FindOrBuildElement("S"),  0.137368);
    fillerMaterial->AddElement(nist->FindOrBuildElement("O"),  0.275010);
}
```

To replace the base or filler with another material from the Geant4 Database (ex. polyethylene): 

```
// DetectorConstruction.hh:
static constexpr G4double baseDensity = 0.97 * CLHEP::g / CLHEP::cm3;

// DetectorConstruction.cc, inside BuildShieldingMaterial():
G4Material* baseMaterial = nist->FindOrBuildMaterial("G4_POLYETHYLENE");
```

For a custom base material not available in NIST, define it the same way as the filler:
```cpp
// DetectorConstruction.hh:
static constexpr G4double baseDensity = 1.19 * CLHEP::g / CLHEP::cm3;

// DetectorConstruction.cc, inside BuildShieldingMaterial():
G4Material* baseMaterial = new G4Material("Base", baseDensity, 3, kStateSolid);
baseMaterial->AddElement(nist->FindOrBuildElement("C"),  0.600000);
baseMaterial->AddElement(nist->FindOrBuildElement("H"),  0.080000);
baseMaterial->AddElement(nist->FindOrBuildElement("O"),  0.320000);
```


## Output
At the end of each run, the simulation prints to the Geant4 console and saves the following shielding parameters to a CSV file (named `shield_wt<X>.csv`, where `X` is the filler wt.%):
 
 <div align="center">

| Parameter | Header name | Unit |
|:---:|:---:|:---:|
| Beam energy | Energy | keV |
| Shield density | Density | g/cm3 |
| Shield Thickness | Thickness | cm |
| Transmission | T | % |
| Linear Attenuation Coefficient | LAC | cm-1 |
| Mass Attenuation Coefficient | MAC | cm2/g |
| Mean Free Path | MFP | cm |
| Effective Atomic Number | Zeff | — |
| Half Value Layer | HVL | cm |
| Tenth Value Layer | TVL | cm |

 </div>

A ROOT histogram file (`histAttenuation.root`) is also generated, containing the transmitted and primary energy spectra.

## Validation and Comparison

### Validation using EpiXS values using the default material 
Multiple runs were performed with $1 \times 10^{6}$ photon primaries using `G4_CONCRETE` with a calcium carbonate filler as the shielding material, varying the filler fraction from 0 to 50 wt% across photon energies of 100–1500 keV. Simulation results were benchmarked against EpiXS 2.0.1 using the EPICS2017 photoatomic library. Geant4 simulation results closely match EpiXS (EPICS2017) across this range with percentage errors less than 3% for all shielding parameters, as shown in Figures 1 to 5. 

<div align="center">

<details>
  <summary>
    <h4>Graphs for Geant4 Simulation vs EpiXS Shielding Parameters Comparison</h4>
  </summary>

  **Figure 3. Linear Attenuation Coefficient**  
  <img width="778" height="618" alt="sim_LAC" src="https://github.com/user-attachments/assets/4abad3a5-df10-4cd1-b2c4-90aaced21cb9" />

  <br>

  **Figure 4. Mass Attenuation Coefficient**  
  <img width="778" height="618" alt="sim_MAC" src="https://github.com/user-attachments/assets/66fed600-d326-4adb-9cf5-cb6f6b0699fc" />

  <br>

  **Figure 5. Half Value Layer**  
  <img width="778" height="618" alt="sim_HVL" src="https://github.com/user-attachments/assets/f642d424-8382-491a-883a-31c3b1ec116c" />

  <br>

  **Figure 6. Mean Free Path**  
  <img width="778" height="618" alt="sim_MFP" src="https://github.com/user-attachments/assets/32ed5e93-7487-40bb-aafb-90504a1f5d78" />

  <br>

  **Figure 7. Effective Atomic Number**  
  <img width="778" height="618" alt="sim_Zeff" src="https://github.com/user-attachments/assets/13032ac2-8a69-4554-a75f-81a6049e786a" />

  <br>

</details>

</div>

As shown in the figures, increasing filler fraction consistently improved shielding parameters across all energies, reflecting the effect of increasing the density and effective atomic number of the material. However, the mass attenuation coefficient tends to converge at higher photon energies because Compton scattering becomes the dominant interaction mechanism. According to Knoll (2010), Compton scattering depends primarily on the electron density of the material. Since the constituent elements of concrete and calcium carbonate (mainly Ca, C, O, Si, and Al) have relatively similar electron densities per gram, the differences in attenuation behavior become less pronounced at energies where Compton scattering is dominant.

<div align="center">
<details><summary><h4>Tables for 662keV Geant4 Simulation vs EpiXS Shielding Parameters Comparison</h4></summary>

**Table 1. Linear Attenuation Coefficient** 
|Filler wt.%|Geant4 LAC (cm-1)|EpiXS LAC (cm-1)|% Error    |
|:---------:|:-------------:|:------------:|:---------:|
|     0     |    0.17677    |   0.17873    |  1.09606  |
|    10     |    0.18022    |   0.18190    |  0.92358  |
|    20     |    0.18382    |   0.18519    |  0.73980  |
|    30     |    0.18673    |   0.18860    |  0.98889  |
|    40     |    0.18975    |   0.19214    |  1.24182  |
|    50     |    0.19346    |   0.19582    |  1.20163  |


**Table 2. Mass Attenuation Coefficient**
|Filler wt.%|Geant4 MAC (cm2/g)|EpiXS MAC (cm2/g)|% Error    |
|:---------:|:--------------:|:-------------:|:---------:|
|     0     |    0.07686     |    0.07771    |  1.09640  |
|    10     |    0.07696     |    0.07767    |  0.92373  |
|    20     |    0.07707     |    0.07764    |  0.73944  |
|    30     |    0.07684     |    0.07761    |  0.98910  |
|    40     |    0.07661     |    0.07757    |  1.24170  |
|    50     |    0.07661     |    0.07754    |  1.20162  |


**Table 3. Mean Free Path**
|Filler wt.%|Geant4 MFP (cm)|EpiXS MFP (cm)|% Error    |
|:---------:|:-----------:|:----------:|:---------:|
|     0     |   5.65700   |  5.59501   |  1.10799  |
|    10     |   5.54879   |  5.49753   |  0.93236  |
|    20     |   5.44022   |  5.39997   |  0.74545  |
|    30     |   5.35529   |  5.30233   |  0.99888  |
|    40     |   5.27004   |  5.20460   |  1.25741  |
|    50     |   5.16888   |  5.10678   |  1.21605  |

**Table 4. Half-Value Layer**

|Filler wt.%|Geant4 HVL (cm)|EpiXS HVL (cm)|% Error    |
|:---------:|:--------:|:----------:|:---------:|
|     0     | 3.92114  |  3.87817   |  1.10787  |
|    10     | 3.84613  |  3.81060   |  0.93229  |
|    20     | 3.77088  |  3.74297   |  0.74556  |
|    30     | 3.71201  |  3.67529   |  0.99902  |
|    40     | 3.65292  |  3.60756   |  1.25722  |
|    50     | 3.58279  |  3.53975   |  1.21605  |

**Table 5. Effective Atomic Number** 
|Filler wt.%|Geant4 Z eff.|EpiXS Z eff.|% Error    |
|:---------:|:-----------:|:----------:|:---------:|
|     0     |   8.56111   |  8.56115   |  0.00047  |
|    10     |   8.68706   |  8.68708   |  0.00025  |
|    20     |   8.81688   |  8.81689   |  0.00008  |
|    30     |   8.95076   |  8.95075   |  0.00016  |
|    40     |   9.08890   |  9.08886   |  0.00036  |
|    50     |   9.23149   |  9.23144   |  0.00053  |

</details>
</div>


### Comparison with a published HDPE-TaS2 Geant4 study

To validate against another Geant4 simulation, the filler material was changed to $\text{TaS}_{2}$, and the base material to HDPE (`G4_POLYETHYLENE`), replicating the composite studied by Alsalmi & Alraddadi (2026). Simulation results show close agreement with the published values of MAC, MFP, and HVL across filler loadings of 0-50 wt% at 100keV, with percentage differences below 2% in all cases. 

<div align="center">
  
<details>

<summary><h4>Tables for HDPE-TaS2 MAC, MFP, and HVL Comparison</h4></summary>


**Table 6. HDPE-TaS2 Mass Attenuation Coefficient**
|Filler wt.% |Simulation MAC (cm²/g)|Author’s MAC (cm²/g)|% Difference|
|:---:|:---:|:---:|:---:|
|0|0.167851|0.171|1.85%|
|10|0.473887|0.476|0.44%|
|20|0.776479|0.780|0.45%|
|35|1.23302|1.240|0.57%|
|50|1.68722|1.69|0.16%|

**Table 7. HDPE-TaS2 Mean Free Path**

|Filler wt.%|Simulation MFP (cm)|Author’s MFP (cm)|% Difference|
|:---:|:---:|:---:|:---:|
|0|6.2384|6.12|1.95%|
|10|2.01944|2.01|0.47%|
|20|1.11639|1.11|0.58%|
|35|0.593381|0.591|0.41%|
|50|0.353509|0.353|0.14%|

**Table 8. HDPE-TaS2 Half-Value Layer** 

| Filler wt.% | Simulation HVL (cm) | Author’s HVL (cm) | % Difference |
|:---:|:---:|:---:|:---:|
| 0 | 4.32413| 4.24| 1.96%|
| 10 | 1.39977| 1.39| 0.72%|
| 20 | 0.77382| 0.77| 0.49%|
| 35 | 0.411301| 0.41| 0.32%|
| 50| 0.245034| 0.244| 0.41%|

</details>
</div>

### Comparison with a published HDPE-W experimental study 

Simulations were also performed across photon energies from 47.9 keV to 248 keV, and the results were compared against EpiXS and measured experimental MAC values reported by Alanazi et al.'s (2026) study. The composite shield was modeled with 15wt% tungsten filler in a HDPE (`G4_POLYETHYLENE`) base matrix. 

As shown in Table. 9, the simulation results agree closely with EpiXS across all energies (<2% error). However, larger discrepancies were observed between some of the experimentally measured values and the simulation results. These deviations likely reflect experimental factors such as sample inhomogeneity, filler agglomeration, or beam hardening effects that are not captured in the Geant4 simulation. 

<div align="center">
<details>

<summary><h4>Tables for HDPE-W MAC Comparison</h4></summary>

<strong> Table 9. HDPE-W Mass Attenuation Coefficient Comparison </strong> 

| Energy (keV) | Simulated MAC | Measured MAC | % Diff | EpiXS MAC | % Error (EpiXS vs Sim) | % Error (EpiXS vs Study) |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 47.9| 1.16799| 1.20| 2.70%| 1.17074| 0.0023%| 2.5%|
| 65.2| 0.599347| 0.71| 16.9%| 0.60049| 0.0019%| 16.7%|
| 83.3| 1.204116| 1.02| 16.6%| 1.21224| 0.0067%| 17.2%|
| 100| 0.809441| 0.66| 20.3%| 0.812317| 0.0035%| 20.7%|
| 118|0.572492| 0.50| 13.5%| 0.575773 | 0.0057%| 14.1%|
| 165|0.311189| 0.32| 2.7%| 0.314230  | 0.0097%| 1.81%|
| 207|0.225360| 0.19| 17.0%| 0.226614 | 0.0055%| 17.6%|
| 248|0.181171| 0.16| 12.4%| 0.183048 | 0.010%| 13.4%|

</div></details>

## Future work

- [ ] Score events of photon interactions (coherent scattering, photoelectric effect, Compton scattering, and pair production) and obtain the interaction cross sections to quantify dominant interaction mechanisms across energies and filler loadings. 
- [ ] Replace the current detector with a realistic NaI scintiallation detector. 
- [ ] Extend scope to neutron, proton, and ion shielding.
- [ ] Add an ICRU tissue phantom downstream of the detector to score absorbed dose and obtain depth-dose profiles from the attenuated beam.
- [ ] Allow users to define new filler materials through macro commands without recompiling. 

## References
Alavian, H., & Tavakoli-Anbaran, H. (2019). Study on gamma shielding polymer composites reinforced with different sizes and proportions of tungsten particles using MCNP code. *Progress in Nuclear Energy, 115*, 91–98. 10.1016/j.pnucene.2019.03.033

Alanazi, S., Alshadokhi, S., Alosime, E., Almurayshid, M., Alsuhybani, M., & Marashdeh, M. (2026). Mechanical, Thermal and X-Ray Shielding Proprties of Lead-Free Composites of HDPE Filled with Metal-Based Powders. *Polymers, 18*(7), 893. 10.3390/polym18070893

Alsalmi, S., & Alraddadi, R. A. B. (2026). First-principles simulation of radiation shielding performance in TaS2–HDPE composites using Geant4. *Scientific Reports, 16*(1), 4415. 10.1038/s41598-025-34418-

Attix, F. H. (1986). *Introduction to radiological physics and radiation dosimetry*. 10.1002/9783527617135

Gibbons, J. P. (2019). *Gibbons’s the Physics of Radiation Therapy*. LWW.

Guo, Z., Lu, Z., Peng, G., Zhang, J., Hua, L., Jia, F., Dong, J., Li, Q., Wang, H., & Jin, Z. (2024). Mussel-inspired structure based CsPbBr3/Aramid nanofiber composite film for lightweight, flexible and superior X-ray shielding. *Composites Science and Technology*, 255, 110700. 10.1016/j.compscitech.2024.110700

Hila, F. C., Asuncion-Astronomo, A., Dingle, C. A. M., Jecong, J. F. M., Javier-Hila, A. M. V., Gili, M. B. Z., Balderas, C. V., Lopez, G. E. P., Guillermo, N. R. D., & Amorsolo, A. V. (2021). EpiXS: A Windows-based program for photon attenuation, dosimetry and shielding based on EPICS2017 (ENDF/B-VIII) and EPDL97 (ENDF/B-VI.8). *Radiation Physics and Chemistry, 182*, 109331. 10.1016/j.radphyschem.2020.109331

Knoll, G. (2010). *Radiation detection and measurement*. John Wiley & Sons.

Labador, C. K., Gili, M. B., & Tumlos, R. (2024). Radiation Attenuation Properties of Concrete Blended with Rice Husk Ash, Oyster Shell Powder, and Ferrous Powder. *The Philippine Journal of Science, 153*(S1). 10.56899/153.s1.23

Yilmaz, M. (2024). Evaluation of Gamma Irradiation Shielding Performance of Polymer Composites Doped with Chamelea Gallina Shells. *International Journal of Pure and Applied Sciences, 10*(2), 385–393. 10.29132/ijpas.1497126

## Acknowledgements
shoutout to my family and my homeboys 🗣️🗣️🗣️ and to the following (webpages, videos, and repositories): 

IAEA Lectures, [Radiation Oncology Physics Handbook Slides](https://www.iaea.org/resources/iaea-publication/radiation-oncology-physics-handbook-slides)

Geant4 Documentation, [Book for Application Developers](https://geant4-userdoc.web.cern.ch/UsersGuides/ForApplicationDeveloper/html/index.html) 

Geant4 Forum, [Forum](https://geant4-forum.web.cern.ch/) 

Jefferson Lab, [Geant4 Tutorials](https://jeffersonlab.github.io/geant4-tutorials/index.html) 

John Francis, [Radiation Shielding](https://github.com/john9francis/radiation-shielding/) (banger repo; my DetectorMessenger functionality is based on his DetectorMessenger.cc.)

Physics Matters (Mustafa Schmidt), [Geant4 Tutorials](https://www.youtube.com/playlist?list=PLLybgCU6QCGWgzNYOV0SKen9vqg4KXeVL)

University College London, [Geant4 Tutorials](https://www.hep.ucl.ac.uk/pbt/wiki/Software/Geant4/Tutorials) 

Zach Hartwig, [Geant4 : A tutorial](https://cmodwiki.psfc.mit.edu/images/7/7d/Geant4Tutorial.pdf) 
