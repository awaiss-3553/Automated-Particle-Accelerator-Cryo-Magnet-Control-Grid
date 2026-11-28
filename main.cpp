#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class AcceleratorSector {
protected:
    string sectorID;
    bool beamActive;

public:
    static int activeSectors;

    AcceleratorSector(string id) : sectorID(id), beamActive(true) {
        activeSectors++;
    }

    virtual ~AcceleratorSector() {
        activeSectors--;
    }

    virtual void executeBeamCycle() = 0;

    friend class SafetyAuditor;

    friend ostream& operator<<(ostream& out, const AcceleratorSector& sector) {
        out << "[Sector: " << sector.sectorID << " | Beam: " << (sector.beamActive ? "LOCKED" : "DUMPED") << "]";
        return out;
    }
};

int AcceleratorSector::activeSectors = 0;

class CryoMagnetModule : virtual public AcceleratorSector {
protected:
    double magnetTempKelvin;

public:
    CryoMagnetModule(string id, double temp) : AcceleratorSector(id), magnetTempKelvin(temp) {}

    void checkCryogenics() {
        cout << "Superconducting magnets [" << sectorID << "] cooled to " << magnetTempKelvin << " K." << endl;
    }
};

class VacuumChamberModule : virtual public AcceleratorSector {
protected:
    double vacuumPressureNanoBar;

public:
    VacuumChamberModule(string id, double pressure) : AcceleratorSector(id), vacuumPressureNanoBar(pressure) {}

    void checkVacuum() {
        cout << "Beam pipe [" << sectorID << "] ultra-high vacuum at " << vacuumPressureNanoBar << " nbar." << endl;
    }
};

class SynchrotronRingSegment : public CryoMagnetModule, public VacuumChamberModule {
private:
    double beamEnergyTeV;

public:
    SynchrotronRingSegment(string id, double temp, double pressure, double energy)
        : AcceleratorSector(id),
          CryoMagnetModule(id, temp),
          VacuumChamberModule(id, pressure),
          beamEnergyTeV(energy) {}

    ~SynchrotronRingSegment() {
        cout << "Sector " << sectorID << " beam dumped and magnets ramped down." << endl;
    }

    double operator+(const SynchrotronRingSegment& other) const {
        return this->beamEnergyTeV + other.beamEnergyTeV;
    }

    void executeBeamCycle() override {
        cout << "\n--- Synchrotron Sector Telemetry: " << *this << " ---" << endl;
        checkCryogenics();
        checkVacuum();
        cout << "Beam Kinetic Energy: " << fixed << setprecision(2) << beamEnergyTeV << " TeV" << endl;
    }
};

class SafetyAuditor {
public:
    void inspectSector(const AcceleratorSector& sector) {
        cout << "Auditor Override -> Inspecting internal state of " << sector.sectorID
             << " (Active Flag: " << sector.beamActive << ")" << endl;
    }
};

int main() {
    SynchrotronRingSegment* northArc = new SynchrotronRingSegment("LHC-ARC-N1", 1.9, 0.002, 6.80);
    SynchrotronRingSegment* southArc = new SynchrotronRingSegment("LHC-ARC-S4", 1.9, 0.003, 6.80);

    AcceleratorSector* colliderRing[2] = { northArc, southArc };

    for (int i = 0; i < 2; i++) {
        colliderRing[i]->executeBeamCycle();
    }

    double collisionEnergy = *northArc + *southArc;
    cout << "\nCombined Center-of-Mass Collision Energy: " << collisionEnergy << " TeV" << endl;

    SafetyAuditor auditor;
    auditor.inspectSector(*northArc);

    cout << "\nActive Accelerator Sectors: " << AcceleratorSector::activeSectors << endl;

    for (int i = 0; i < 2; i++) {
        delete colliderRing[i];
    }

    cout << "Active Sectors After Beam Dump: " << AcceleratorSector::activeSectors << endl;

    return 0;
}
