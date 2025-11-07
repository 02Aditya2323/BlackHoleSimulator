# Black Hole Gravitational Lensing Simulator 🌌

An interactive real-time physics simulation that visualizes **Einstein's theory of general relativity** through gravitational lensing effects around a black hole. Built with C++ and GPU shaders, this project combines physics simulation with discrete mathematics concepts to create an educational visualization tool.

## 🎯 Project Overview

This simulator demonstrates how massive objects like black holes warp spacetime and bend light paths. Users can interact with the black hole in real-time, observing gravitational lensing effects while exploring graph theory representations of stellar gravitational networks.

### Key Highlights
- ⚡ **60 FPS Performance** with 800+ particles
- 🎨 **GPU-Accelerated Shaders** for real-time spacetime warping
- 📊 **Interactive Graph Theory Overlay** showing discrete math concepts
- 🎮 **Fully Interactive** - drag, resize, and manipulate the black hole
- 🔬 **Physically Accurate** - implements simplified general relativity equations

## ✨ Features

### Physics Simulation
- **Gravitational Lensing**: Light bending calculated using inverse-square distance laws
- **Event Horizon**: Black region where escape velocity exceeds speed of light (0.5× radius)
- **Photon Sphere**: Unstable orbit where light circles the black hole (1.8× radius)
- **Accretion Disk**: Glowing matter orbiting the black hole (2× radius)
- **Gravitational Redshift**: Color shifting effect near intense gravitational fields
- **Spacetime Grid Warping**: Visual representation of curved spacetime

### Interactive Controls
- **Click & Drag**: Move the black hole anywhere in space
- **Dynamic Parameters**: Adjust radius and lensing strength in real-time
- **Procedural Starfield**: Generate new random star configurations (800 stars)
- **Graph Visualization Toggle**: Switch between physics and discrete math views

### Graph Theory Visualization
- **Real-time Graph Construction**: Stars as vertices, gravitational influences as edges
- **Dynamic Metrics**: Live calculation of |V|, |E|, graph density, and vertex degrees
- **Adjacency Visualization**: Color-coded bars showing connection strengths
- **Graph Classification**: Automatic identification of sparse/dense graph types

## ⌨️ Controls

| Key | Action | Details |
|-----|--------|--------|
| **Mouse Click & Drag** | Move Black Hole | Reposition the singularity anywhere on screen |
| **UP Arrow** | Increase Radius | Make the black hole larger (+2 units/frame) |
| **DOWN Arrow** | Decrease Radius | Make the black hole smaller (min: 30 units) |
| **RIGHT Arrow** | Increase Lensing | Strengthen gravitational warping effect |
| **LEFT Arrow** | Decrease Lensing | Weaken gravitational warping effect |
| **G** | Toggle Graph View | Show/hide discrete mathematics overlay |
| **R** | Reset Simulation | Return to default parameters |
| **S** | New Starfield | Generate fresh random star configuration |

## 📐 Discrete Mathematics Concepts

### Module 6: Graphs and Relations

**Graph Representation**
- **Vertices (V)**: Each star in space represents a node (|V| = 801, including black hole)
- **Edges (E)**: Gravitational influence between objects within threshold distance
- **Weighted Edges**: Weight = 1/distance² (mimicking gravitational strength)

**Graph Properties**
- **Type**: Undirected, weighted, connected (via black hole as hub)
- **Adjacency Matrix A**: `A[i][j] = 1` if `distance(i,j) < 150`, else `0`
- **Matrix Size**: 801 × 801 (computationally intensive!)
- **Density**: `|E| / (|V|(|V|-1)/2)` - dynamically calculated
- **Classification**: Sparse graph (density typically < 0.01)

**Graph Metrics Displayed**
- `|V|`: Total number of vertices (stars + black hole)
- `|E|`: Total number of edges (gravitational connections)
- **Density**: How interconnected the graph is
- **Black Hole Degree**: Number of stars within gravitational influence radius (4× black hole radius)

**Adjacency & Connectivity**
- Stars within 150 units are considered "adjacent"
- All stars connected through black hole hub (connected graph)
- Edge weights visualized as colored bars (orange = strong, yellow = weak)

### Module 5: Functions

**Bijective Mapping**
- Each screen pixel `(x, y)` maps to exactly one warped color value via the shader function
- Function: `f: ℝ² → RGBA` where `f(pixel) = texture(bentUV)`
- One-to-one correspondence ensures no pixel collision

**Function Composition**
The rendering pipeline chains multiple functions:
```
distance(star, blackhole) → 
  lensing_strength(distance) → 
    pixel_displacement(strength) → 
      final_color(displacement)
```

**Injective Functions**
- Distance-to-color mapping for visual effects
- Each unique distance value produces a unique visual appearance
- Speed-to-color function (redshift) is injective within the photon sphere

### Module 3: Relations

**Binary Relations**
- **Gravitational Influence**: `R = {(s, b) | distance(s, b) < threshold}`
- Stars and black hole form ordered pairs based on distance

**Relation Properties**
- **Symmetric**: If star A influences B, then B influences A (undirected edges)
- **Reflexive**: Every star is related to itself (distance = 0)
- **Transitive**: Not necessarily true (A→B and B→C doesn't imply A→C)

### Module 1: Set Theory

**Set Operations**
- **Universal Set U**: All 800 stars in the simulation
- **Captured Set C**: `{s ∈ U | distance(s, blackhole) < event_horizon}`
- **Influenced Set I**: `{s ∈ U | distance(s, blackhole) < 4×radius}`
- **Distant Set D**: `U \ (C ∪ I)` (complement)

**Set Partitioning**
Stars are partitioned into disjoint regions:
- **Inside Event Horizon**: Lost forever (R < 0.5× radius)
- **Near Field**: Strongly influenced (0.5× < R < 4× radius)
- **Far Field**: Weakly influenced (R > 4× radius)

## 🛠️ Technical Implementation

### Architecture
```
gravity.cpp
├── GPU Shader (GLSL)
│   ├── Fragment Shader: Gravitational lensing calculations
│   ├── UV Coordinate Warping: Bend light paths
│   └── Color Effects: Accretion disk, photon sphere, redshift
├── CPU Logic (C++)
│   ├── Star Generation: Procedural starfield with random distribution
│   ├── Physics Simulation: Distance calculations, influence detection
│   ├── Graph Construction: Dynamic edge/vertex computation
│   └── User Input: Mouse/keyboard event handling
└── Rendering Pipeline
    ├── Background Texture: Stars + grid rendered to texture
    ├── Shader Application: Texture warped by gravitational lens
    └── UI Overlay: Statistics and controls display
```

### Physics Engine Details

**Gravitational Lensing Formula**
```glsl
float lensing = lensStrength * (radius² / distance²)
vec2 bentUV = originalUV + normalize(toHole) * lensing
```

This implements a simplified version of the gravitational lensing equation where light deflection is inversely proportional to the square of the distance.

**Visual Effects**
1. **Event Horizon** (R < 0.5× radius): Pure black - no light escapes
2. **Photon Sphere** (R ≈ 1.8× radius): Bright yellow-white ring where light orbits
3. **Accretion Disk** (R ≈ 2× radius): Orange glow representing superheated matter
4. **Gravitational Redshift** (R < 3× radius): Colors shift toward red spectrum

**Starfield Generation**
- Uses Mersenne Twister RNG (seed = 42 for reproducibility)
- 800 stars distributed uniformly across screen
- 5 color types: white, orange-tinted, blue-tinted, red-tinted, cool white
- Sizes range from 1-3 pixels with additional glow halos

### Graph Theory Engine

**Dynamic Graph Construction Algorithm**
```cpp
// Pseudo-code for edge counting
for each star i:
    for each star j (where j > i):
        if distance(star_i, star_j) < INFLUENCE_RADIUS:
            edgeCount++
            
for each star s:
    if distance(s, blackhole) < 4 × blackhole_radius:
        blackHoleEdges++
```

**Performance Optimization**
- Graph calculations run every frame but optimized for N=800
- O(N²) complexity for full adjacency matrix (not displayed, only counted)
- Only nearby edges (30 max) visualized to maintain readability
- Distance threshold = 150 units balances detail vs performance

**Visualization Features**
- Color-coded edge weights: Orange (strong) → Yellow (weak)
- Bar length proportional to gravitational strength
- Real-time updates as black hole moves
- Density calculation: `|E| / (|V|×(|V|-1)/2)`

## 💻 Building & Running

### Prerequisites
- **C++ Compiler**: Clang/GCC with C++17 support
- **Raylib**: Graphics library for window management and rendering
- **OpenGL**: GPU shader support (Metal on macOS)

### Installation (macOS)

```bash
# Install Raylib via Homebrew
brew install raylib

# Clone repository
git clone https://github.com/02Aditya2323/BlackHoleSimulator.git
cd BlackHoleSimulator

# Compile
clang++ -std=c++17 gravity.cpp -o blackhole \
  -lraylib \
  -framework OpenGL \
  -framework Cocoa \
  -framework IOKit

# Run
./blackhole
```

### Installation (Linux)

```bash
# Install Raylib (Ubuntu/Debian)
sudo apt install libraylib-dev

# Compile
g++ -std=c++17 gravity.cpp -o blackhole -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Run
./blackhole
```

### Installation (Windows)

```bash
# Download Raylib from: https://www.raylib.com/
# Use MinGW or Visual Studio

# MinGW compile
g++ -std=c++17 gravity.cpp -o blackhole.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

## 🎓 Educational Value

This project serves as an interdisciplinary learning tool bridging:

### Computer Science
- **Graphics Programming**: GPU shaders, texture rendering, real-time rendering pipelines
- **Data Structures**: Vectors, graphs, adjacency matrices
- **Algorithms**: BFS-like graph traversal for connection detection
- **Discrete Mathematics**: Practical application of graph theory, functions, relations, sets

### Physics
- **General Relativity**: Spacetime curvature, gravitational lensing
- **Astrophysics**: Black hole properties, event horizons, accretion disks
- **Optics**: Light path bending, redshift phenomena

### Mathematics
- **Graph Theory**: Weighted graphs, adjacency, connectivity
- **Functions**: Bijections, compositions, injections
- **Relations**: Binary relations, symmetry, reflexivity
- **Set Theory**: Partitioning, operations, complements

## 📊 Performance Characteristics

- **Frame Rate**: 55-60 FPS (1400×900 resolution)
- **Particles**: 800 stars + 1 black hole
- **Shader Cost**: ~3ms per frame (GPU-accelerated)
- **Graph Calculations**: ~2ms per frame (O(N²) optimized)
- **Platform**: Optimized for Apple M1 (Metal API) but portable

## 🔬 Future Enhancements

- [ ] 3D visualization mode
- [ ] Multiple black hole interactions
- [ ] Stellar orbits and proper motion
- [ ] Schwarzschild radius calculations
- [ ] Save/load configurations
- [ ] Export graph data to GraphML format
- [ ] Time dilation visualization
- [ ] Gravitational wave effects

## 🙏 Acknowledgments

- **Raylib**: Excellent graphics library for rapid prototyping
- **Einstein**: For general relativity (obviously)
- **Graph Theory**: Discrete Mathematics Module 6 concepts

## 📄 License

MIT License - feel free to use for educational purposes

## 👤 Author

**Aditya**  
GitHub: [@02Aditya2323](https://github.com/02Aditya2323)

---

*Exploring the intersection of physics, mathematics, and computer graphics* 🌌
