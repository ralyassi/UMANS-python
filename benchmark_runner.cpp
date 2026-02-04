#include <iostream>
#include <chrono>
#include <string>
#include "core/crowdSimulator.h"

int main(int argc, char** argv) {
    std::string scenario_file = "benchmark_scenario.xml";
    
    if (argc > 1) {
        scenario_file = argv[1];
    }
    
    std::cout << "Loading scenario: " << scenario_file << std::endl;
    
    // Create the simulator from config file
    CrowdSimulator* simulator = CrowdSimulator::FromConfigFile(scenario_file);
    
    if (!simulator) {
        std::cerr << "Failed to load scenario from " << scenario_file << std::endl;
        return 1;
    }
    
    std::cout << "Scenario loaded successfully" << std::endl;
    std::cout << "Number of agents: " << simulator->GetWorld()->GetAgents().size() << std::endl;
    
    // Run simulation with detailed timing for longer scenario
    int frame_count = 1000;  // 10 seconds of simulation at 0.1s delta
    int checkpoint_interval = 100;
    
    std::cout << "\nRunning " << frame_count << " frames..." << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    auto checkpoint = start;
    
    for (int i = 0; i < frame_count; i += checkpoint_interval) {
        simulator->RunSimulationSteps(checkpoint_interval);
        
        auto now = std::chrono::high_resolution_clock::now();
        auto segment_time = std::chrono::duration_cast<std::chrono::milliseconds>(now - checkpoint);
        
        std::cout << "  Frames " << i << "-" << (i + checkpoint_interval) 
                  << ": " << segment_time.count() << "ms ("
                  << (float)segment_time.count() / checkpoint_interval << "ms/frame)" 
                  << std::endl;
        
        checkpoint = now;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "\n=== Final Benchmark Results ===" << std::endl;
    std::cout << "  Total frames: " << frame_count << std::endl;
    std::cout << "  Total time: " << elapsed.count() << "ms" << std::endl;
    std::cout << "  Average per frame: " << (float)elapsed.count() / frame_count << "ms" << std::endl;
    std::cout << "  FPS: " << (1000.0f * frame_count / elapsed.count()) << std::endl;
    std::cout << "  Simulated time: " << (frame_count * 0.1f) << "s" << std::endl;
    
    delete simulator;
    return 0;
}
