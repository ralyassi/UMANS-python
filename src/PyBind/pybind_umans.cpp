/* UMANS pybind11 Python binding.
**
** A header-only-pybind11 alternative to the boost::python wrapper in PyAPI.cpp: same CrowdSimulator
** API surface, but no Boost dependency and with NumPy array I/O. Build with -DWITH_PYBIND11_API=ON.
**
** Part of the UMANS-python distribution; licensed MIT, the same license as UMANS (see COPYING).
**
** UMANS: Unified Microscopic Agent Navigation Simulator
** Copyright (C) 2018-2020  Centre Inria de l'Universite de Rennes - Rainbow - Julien Pettre
** pybind11 binding (C) 2026  Rashid Alyassi
*/
#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include <core/crowdSimulator.h>

#include <clocale>
#include <limits>
#include <string>

#ifdef _OPENMP
#include <omp.h>
#endif

namespace py = pybind11;

/// Thin lifetime/owner around a CrowdSimulator, mirroring PyAPI.cpp's UMANS class but with NumPy I/O.
class UMANS
{
private:
    CrowdSimulator* cs = nullptr;

public:
    UMANS() = default;
    ~UMANS() { delete cs; cs = nullptr; }

    bool startSimulation(const std::string& configFileName, int numberOfThreads = 1)
    {
        std::setlocale(LC_NUMERIC, "en_US.UTF-8");
#ifdef _OPENMP
        omp_set_num_threads(numberOfThreads);
#endif
        cs = CrowdSimulator::FromConfigFile(configFileName);
        if (cs == nullptr)
            return false;
        cs->GetWorld()->SetNumberOfThreads(numberOfThreads);
        return true;
    }

    float getSimulationTimeStep() { return cs ? cs->GetWorld()->GetDeltaTime() : -1.0f; }

    bool doSimulationSteps(int nrSteps)
    {
        if (cs == nullptr)
            return false;
        cs->RunSimulationSteps(nrSteps);
        return true;
    }

    /// [N, 7] float64: id, position_x, position_y, velocity_x, velocity_y, viewDir_x, viewDir_y.
    py::array_t<double> getAgentPositions()
    {
        const auto n = cs ? (py::ssize_t)cs->GetWorld()->GetAgents().size() : (py::ssize_t)0;
        py::array_t<double> out({n, (py::ssize_t)7});
        if (n == 0)
            return out;
        const auto& agents = cs->GetWorld()->GetAgents();
        auto r = out.mutable_unchecked<2>();
        for (py::ssize_t i = 0; i < n; ++i)
        {
            r(i, 0) = (double)agents[i]->getID();
            r(i, 1) = agents[i]->getPosition().x;
            r(i, 2) = agents[i]->getPosition().y;
            r(i, 3) = agents[i]->getVelocity().x;
            r(i, 4) = agents[i]->getVelocity().y;
            r(i, 5) = agents[i]->getViewingDirection().x;
            r(i, 6) = agents[i]->getViewingDirection().y;
        }
        return out;
    }

    /// data: [N, >=5] float64 rows (id, px, py, vx, vy[, viewDir_x, viewDir_y]); overrides agent state.
    bool setAgentPositions(py::array_t<double, py::array::c_style | py::array::forcecast> data)
    {
        if (cs == nullptr)
            return false;
        auto r = data.unchecked<2>();
        for (py::ssize_t i = 0; i < r.shape(0); ++i)
        {
            auto agent = cs->GetWorld()->GetAgent((int)r(i, 0));
            if (agent == nullptr)
                continue;
            Vector2D position(r(i, 1), r(i, 2));
            Vector2D velocity(r(i, 3), r(i, 4));
            Vector2D viewingDirection = (r.shape(1) >= 7) ? Vector2D(r(i, 5), r(i, 6)) : velocity;
            agent->setPosition(position);
            agent->setVelocity_ExternalApplication(velocity, viewingDirection);
        }
        return true;
    }

    int addAgent(float x, float y, float radius, float prefSpeed, float maxSpeed,
                 float maxAcceleration, int policyID, int customID = -1)
    {
        if (cs == nullptr)
            return -1;
        Agent::Settings settings;
        settings.radius_ = radius;
        settings.preferred_speed_ = prefSpeed;
        settings.max_speed_ = maxSpeed;
        settings.max_acceleration_ = maxAcceleration;
        settings.policy_ = cs->GetPolicy(policyID);
        auto agent = cs->GetWorld()->AddAgent(
            Vector2D(x, y), settings,
            (customID >= 0 ? (size_t)customID : std::numeric_limits<size_t>::max()));
        if (agent == nullptr)
            return -1;
        agent->setGoal(agent->getPosition());  // park at start until a goal is set
        return (int)agent->getID();
    }

    bool removeAgent(int id) { return cs ? cs->GetWorld()->RemoveAgent(id) : false; }

    bool setAgentGoal(int id, float x, float y)
    {
        if (cs == nullptr)
            return false;
        auto* agent = cs->GetWorld()->GetAgent(id);
        if (agent == nullptr)
            return false;
        agent->setGoal(Vector2D(x, y));
        return true;
    }

    int getNumberOfAgents() { return cs ? (int)cs->GetWorld()->GetAgents().size() : 0; }

    bool cleanUp()
    {
        if (cs == nullptr)
            return false;
        delete cs;
        cs = nullptr;
        return true;
    }
};

PYBIND11_MODULE(umans, m)
{
    m.doc() = "pybind11 binding for UMANS (Unified Microscopic Agent Navigation Simulator)";
    py::class_<UMANS>(m, "UMANS")
        .def(py::init<>())
        .def("start_simulation", &UMANS::startSimulation, py::arg("config_file"),
             py::arg("num_threads") = 1)
        .def("get_simulation_time_step", &UMANS::getSimulationTimeStep)
        .def("do_simulation_steps", &UMANS::doSimulationSteps, py::arg("n_steps"))
        .def("get_agent_positions", &UMANS::getAgentPositions)
        .def("set_agent_positions", &UMANS::setAgentPositions, py::arg("data"))
        .def("add_agent", &UMANS::addAgent, py::arg("x"), py::arg("y"), py::arg("radius"),
             py::arg("pref_speed"), py::arg("max_speed"), py::arg("max_acceleration"),
             py::arg("policy_id"), py::arg("custom_id") = -1)
        .def("remove_agent", &UMANS::removeAgent, py::arg("id"))
        .def("set_agent_goal", &UMANS::setAgentGoal, py::arg("id"), py::arg("x"), py::arg("y"))
        .def("get_number_of_agents", &UMANS::getNumberOfAgents)
        .def("clean_up", &UMANS::cleanUp);
}
