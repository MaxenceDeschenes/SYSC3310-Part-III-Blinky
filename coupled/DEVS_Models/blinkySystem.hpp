#ifndef __BLINKY_SYSTEM_HPP__
#define __BLINKY_SYSTEM_HPP__

// This is a coupled model, meaning it has no internal computation, and is
// used to connect atomic models.  So, it is necessary to include coupled.hpp
#include <modeling/devs/coupled.hpp>

#ifdef EMBED
    #include "../../IO_Models/accelerometerInput.hpp"
    #include "../../IO_Models/digitalInput.hpp"
    #include "../../IO_Models/digitalOutput.hpp"
    #include "../../IO_Models/joystickInput.hpp"
    #include "../../IO_Models/lcdOutput.hpp"
    #include "../../IO_Models/lightSensorInput.hpp"
    #include "../../IO_Models/microphoneInput.hpp"
    #include "../../IO_Models/pwmOutput.hpp"
    #include "../../IO_Models/temperatureSensorInput.hpp"
#else
    #include <lib/iestream.hpp>
#endif

// We include any models that are directly contained within this coupled model

#include <satellite.hpp>
#include <odu.hpp>

namespace cadmium::blinkySystem {
    class blinkySystem : public Coupled {
        public:
        blinkySystem(const std::string& id): Coupled(id){

            // Declare and initialize all controller models (non-input/output)
            auto satellite = addComponent<Satellite>("satellite");
            auto odu = addComponent<Odu>("odu");

            // Connect any non-input/output models with coupling
            addCoupling(satellite->out,odu->in);

        }
    };
} // namespace cadmium::blinkySystem

#endif // __BLINKY_SYSTEM_HPP__
