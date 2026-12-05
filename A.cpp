#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class LunarDustFaultException : public exception {
private:
    string diagnosticMessage;

public:
    LunarDustFaultException(string msg) : diagnosticMessage(msg) {}

    const char* what() const noexcept override {
        return diagnosticMessage.c_str();
    }
};

template <typename T>
class TelemetryWindow {
private:
    T data[3];
    int count;

public:
    TelemetryWindow() : count(0) {}

    void pushSample(T value) {
        if (count < 3) {
            data[count++] = value;
        }
    }

    T computeSpan() const {
        if (count == 0) {
            return 0;
        }
        T low = data[0];
        T high = data[0];
        for (int i = 1; i < count; i++) {
            if (data[i] < low) {
                low = data[i];
            }
            if (data[i] > high) {
                high = data[i];
            }
        }
        return high - low;
    }
};

class OrbitalRelayBeacon {
private:
    string satelliteTag;
    double signalLatencyMs;

public:
    OrbitalRelayBeacon(string tag, double latency) : satelliteTag(tag), signalLatencyMs(latency) {}

    void confirmUplink() const {
        cout << "Telemetry routed via Lunar Relay [" << satelliteTag << "] (Latency: "
             << fixed << setprecision(1) << signalLatencyMs << " ms)." << endl;
    }
};

class RegolithExcavatorDrum {
private:
    double torqueLoadNm;

public:
    RegolithExcavatorDrum(double torque) : torqueLoadNm(torque) {}

    void verifyExcavationLoad() const {
        if (torqueLoadNm > 850.0) {
            throw LunarDustFaultException("MECHANICAL JAM: Bucket-wheel torque exceeded 850 Nm limit.");
        }
        cout << "Bucket-wheel excavator drum operating at " << fixed << setprecision(1)
             << torqueLoadNm << " Nm torque." << endl;
    }
};

class LunarSurfaceRig {
protected:
    string harvesterID;
    bool operational;

public:
    static int activeRigs;

    LunarSurfaceRig(string id) : harvesterID(id), operational(true) {
        activeRigs++;
    }

    virtual ~LunarSurfaceRig() {
        activeRigs--;
    }

    virtual void runExtractionCycle() = 0;

    friend ostream& operator<<(ostream& out, const LunarSurfaceRig& rig) {
        out << "[Lunar Rig: " << rig.harvesterID << " | Drive: " << (rig.operational ? "EXCAVATING" : "PARKED") << "]";
        return out;
    }
};

int LunarSurfaceRig::activeRigs = 0;

class ThermalSinteringModule : virtual public LunarSurfaceRig {
protected:
    double kilnTempCelsius;

public:
    ThermalSinteringModule(string id, double temp) : LunarSurfaceRig(id), kilnTempCelsius(temp) {}

    void checkSolarKiln() {
        if (kilnTempCelsius < 700.0) {
            throw LunarDustFaultException("EXTRACTION FAULT: Solar concentrator kiln below 700 C outgassing threshold.");
        }
        cout << "Solar sintering kiln [" << harvesterID << "] outgassing at " << kilnTempCelsius << " C." << endl;
    }
};

class CryoGasSeparatorModule : virtual public LunarSurfaceRig {
protected:
    double canisterPressureBar;

public:
    CryoGasSeparatorModule(string id, double pressure) : LunarSurfaceRig(id), canisterPressureBar(pressure) {}

    void checkIsotopeStorage() {
        cout << "Helium-3 cryo-tank [" << harvesterID << "] containment pressure: " << canisterPressureBar << " bar." << endl;
    }
};

class AutonomousHeliumHarvester : public ThermalSinteringModule, public CryoGasSeparatorModule {
private:
    RegolithExcavatorDrum excavator;
    OrbitalRelayBeacon* relayLink;
    TelemetryWindow<double> thermalDriftLog;
    double helium3YieldGrams;

public:
    AutonomousHeliumHarvester(string id, double kilnTemp, double pressureBar, double torqueNm, OrbitalRelayBeacon* relay, double yieldGrams)
        : LunarSurfaceRig(id),
          ThermalSinteringModule(id, kilnTemp),
          CryoGasSeparatorModule(id, pressureBar),
          excavator(torqueNm),
          relayLink(relay),
          helium3YieldGrams(yieldGrams) {
        thermalDriftLog.pushSample(-142.5);
        thermalDriftLog.pushSample(-118.0);
        thermalDriftLog.pushSample(-129.4);
    }

    ~AutonomousHeliumHarvester() {
        cout << "Harvester " << harvesterID << " dust shields sealed and parked for lunar night." << endl;
    }

    double operator+(const AutonomousHeliumHarvester& other) const {
        return this->helium3YieldGrams + other.helium3YieldGrams;
    }

    void runExtractionCycle() override {
        cout << "\n--- Lunar Helium-3 Harvester Telemetry: " << *this << " ---" << endl;
        if (relayLink != nullptr) {
            relayLink->confirmUplink();
        }
        excavator.verifyExcavationLoad();
        checkSolarKiln();
        checkIsotopeStorage();
        cout << "Surface Temperature Swing: " << fixed << setprecision(1) << thermalDriftLog.computeSpan() << " C" << endl;
        cout << "Refined Helium-3 Output: " << setprecision(2) << helium3YieldGrams << " grams" << endl;
    }
};

int main() {
    OrbitalRelayBeacon gatewayOrbit("LUNAR-GATEWAY-R2", 42.8);

    AutonomousHeliumHarvester* rigAlpha = new AutonomousHeliumHarvester("HE3-SHACKLETON-01", 820.0, 145.0, 610.5, &gatewayOrbit, 38.45);
    AutonomousHeliumHarvester* rigBeta = new AutonomousHeliumHarvester("HE3-TYCHO-02", 790.0, 138.0, 915.0, &gatewayOrbit, 29.10);

    LunarSurfaceRig* lunarFleet[2] = { rigAlpha, rigBeta };

    for (int i = 0; i < 2; i++) {
        try {
            lunarFleet[i]->runExtractionCycle();
        } catch (const LunarDustFaultException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    double combinedIsotopeYield = *rigAlpha + *rigBeta;
    cout << "\nCombined Fleet Helium-3 Yield: " << fixed << setprecision(2) << combinedIsotopeYield << " grams" << endl;

    cout << "\nActive Lunar Harvesters: " << LunarSurfaceRig::activeRigs << endl;

    for (int i = 0; i < 2; i++) {
        delete lunarFleet[i];
    }

    cout << "Active Harvesters After Hibernation: " << LunarSurfaceRig::activeRigs << endl;

    return 0;
}
