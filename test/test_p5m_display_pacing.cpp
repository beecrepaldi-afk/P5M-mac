#include "macFrameCadence.h"
#include "macDisplayPacing.h"
#include <cassert>
#include <cmath>
#include <limits>

using p5m::display::decidePacing;

static bool near(double a, double b) { return std::abs(a - b) < 0.000001; }

int main()
{
    using namespace p5m::display;
    const double lead = guidedFlipLead({.002, .008, .002, .008}, 4, .0005, .0005);
    assert(near(lead, .002) || near(lead, .008));
    assert(near(guidedFlipLead({.003, .004, .005, .009}, 4, .001, .002), .0035));
    assert(near(guidedFlipLead({.003, .004, .008}, 3, 0, 0), .004));
    // The copy arrives 4 ms after its original. Space it at 16.67 ms
    // on screen, even when the original's presentation is still pending.
    const double slot1 = 10.005 + 1.0/60;
    assert(near(predictionTarget(10.004, 10, 0, .005, 60, 1), slot1));
    assert(near(predictionTarget(10.007, 10, 10.005, .004, 60, 1), slot1));
    assert(near(predictionTarget(10.023, 10, 10.005, .004, 60, 2), slot1 + 1.0/60));
    assert(!predictionTarget(10.017, 10, 10.005, .005, 60, 1));
    assert(!predictionTarget(10.004, 10, 0, .005, 60, 0));
    assert(!predictionTarget(10.004, 0, 0, .005, 60, 1));
    assert(!predictionTarget(10.004, 10, 0, .005, 30, 1));
    FrameCadence cadence;
    for(int i = 0; i < 60; i++) {
        cadence.observe(i % 2, i * 100, 100);
        assert(cadence.replaceCopy() == (i >= 5 && i % 2));
        assert(!cadence.fullRate());
    }
    for(int i = 60; i < 180; i++) {
        cadence.observe(i % 8 == 0, i * 100, 100);
        assert(!cadence.replaceCopy());
        assert(!cadence.fullRate());
    }
    for(int i = 180; i < 196; i++)
        cadence.observe(false, i * 100, 100);
    assert(cadence.fullRate());
    cadence.observe(false, 19700, 100);
    assert(!cadence.fullRate());
    for(int i = 0; i < 30; i++) {
        cadence.observe(i % 3 != 0, i * 100, 100);
        assert(cadence.replaceCopy() == (i >= 8 && i % 3 != 0));
    }
    assert(HalfStep::supported(59.94, 120));
    assert(!HalfStep::supported(60, 60));
    assert(!HalfStep::supported(60, 90));
    HalfStep step{42, 10};
    assert(step.due(42, 10 + 1.0/120, 60));
    assert(!step.due(44, 10 + 1.0/120, 60));
    assert(!step.due(42, 10 + 1.0/60, 60));
    assert(!step.due(42, 10, 60));
    // A janela passa do Air fixo a um monitor VRR e volta a um monitor fixo.
    const auto air = decidePacing(1.0/60.0, 1.0/60.0, 60.0);
    assert(!air.variableRefresh && !air.useDisplayLink);
    assert(near(air.minimumFramesPerSecond, 60.0));
    assert(near(air.maximumFramesPerSecond, 60.0));
    assert(near(air.preferredFramesPerSecond, 60.0));
    const auto vrr = decidePacing(1.0/120.0, 1.0/40.0, 120.0);
    assert(vrr.variableRefresh && vrr.useDisplayLink);
    assert(near(vrr.minimumFramesPerSecond, 40.0));
    assert(near(vrr.maximumFramesPerSecond, 120.0));
    assert(near(vrr.preferredFramesPerSecond, 60.0));
    const auto fixed144 = decidePacing(1.0/144.0, 1.0/144.0, 144.0);
    assert(!fixed144.variableRefresh && !fixed144.useDisplayLink);
    assert(near(fixed144.preferredFramesPerSecond, 144.0));

    // 120 Hz sem intervalos não é prova de atualização variável.
    const auto missing = decidePacing(0.0, 0.0, 120.0);
    assert(!missing.variableRefresh && !missing.useDisplayLink);
    assert(near(missing.maximumFramesPerSecond, 120.0));
    const auto roundedFixed = decidePacing(1.0/60.000001, 1.0/60.0, 60.000001);
    assert(!roundedFixed.variableRefresh && !roundedFixed.useDisplayLink);

    // A preferência acompanha a fonte sem ultrapassar os limites da tela.
    assert(near(decidePacing(1.0/120.0, 1.0/40.0, 120.0, 30.0).preferredFramesPerSecond, 40.0));
    assert(near(decidePacing(1.0/120.0, 1.0/40.0, 120.0, 240.0).preferredFramesPerSecond, 120.0));
    const auto capped = decidePacing(1.0/120.0, 1.0/40.0, 90.0, 120.0);
    assert(near(capped.maximumFramesPerSecond, 90.0));
    assert(near(capped.preferredFramesPerSecond, 90.0));

    assert(!decidePacing(1.0/120.0, 1.0/40.0, 120.0, 60.0, false).useDisplayLink);
    assert(!decidePacing(1.0/120.0, 1.0/40.0, 120.0, 60.0, true, 0).useDisplayLink);
    assert(decidePacing(1.0/60.0, 1.0/60.0, 60.0, 60.0, false, 1).useDisplayLink);

    // Dados inválidos são tratados sem NaN, ranges invertidos ou divisão por zero.
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();
    for(double invalid : {nan, inf, -1.0, 0.0})
    {
        const auto invalidSpec = decidePacing(invalid, invalid, invalid);
        assert(!invalidSpec.variableRefresh && !invalidSpec.useDisplayLink);
        assert(near(invalidSpec.preferredFramesPerSecond, 60.0));
        assert(decidePacing(invalid, invalid, invalid, invalid, false, 1).useDisplayLink);
        const auto invalidSource = decidePacing(1.0/120.0, 1.0/40.0, 120.0, invalid);
        assert(near(invalidSource.preferredFramesPerSecond, 60.0));
    }
    const auto inverted = decidePacing(1.0/40.0, 1.0/120.0, 120.0);
    assert(!inverted.variableRefresh && !inverted.useDisplayLink);
    const auto impossibleCap = decidePacing(1.0/120.0, 1.0/40.0, 30.0);
    assert(!impossibleCap.variableRefresh && !impossibleCap.useDisplayLink);
    assert(near(impossibleCap.minimumFramesPerSecond, 30.0));
    const auto noMaximum = decidePacing(1.0/120.0, 1.0/40.0, 0.0);
    assert(noMaximum.variableRefresh && noMaximum.useDisplayLink);
    assert(near(noMaximum.maximumFramesPerSecond, 120.0));
}
