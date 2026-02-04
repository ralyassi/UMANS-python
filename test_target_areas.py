#!/usr/bin/env python3
"""Test script for target-areas feature - validates XML structure."""

import xml.etree.ElementTree as ET
import sys

def test_file(filepath):
    """Test a single XML file for target-areas structure."""
    try:
        tree = ET.parse(filepath)
        root = tree.getroot()
        world = root.find('World')
        
        if world is None:
            print(f"✗ {filepath}: No World element")
            return False
        
        targets = world.find('TargetAreas')
        if targets is not None:
            target_list = targets.findall('TargetArea')
            print(f"✓ {filepath}: {len(target_list)} target-areas found")
        else:
            print(f"✓ {filepath}: No TargetAreas (optional)")
        
        agents = world.find('Agents')
        if agents is not None:
            agent_list = agents.findall('Agent')
            print(f"  - {len(agent_list)} agents")
            
            # Check goal types
            target_area_goals = 0
            point_goals = 0
            for agent in agent_list:
                goal = agent.find('Goal')
                if goal is not None:
                    if goal.get('targetArea') is not None:
                        target_area_goals += 1
                    else:
                        point_goals += 1
            
            if target_area_goals > 0:
                print(f"    - {target_area_goals} agents with target-area goals")
            if point_goals > 0:
                print(f"    - {point_goals} agents with point-based goals")
        
        return True
        
    except Exception as e:
        print(f"✗ {filepath}: {e}")
        return False

def main():
    """Run all tests."""
    print("Testing target-areas feature...")
    print()
    
    files = [
        "examples/TestTargetAreas.xml",
        "examples/TestTargetAreasAgents.xml"
    ]
    
    results = []
    for filepath in files:
        results.append(test_file(filepath))
        print()
    
    if all(results):
        print("✓ All tests passed!")
        return 0
    else:
        print("✗ Some tests failed")
        return 1

if __name__ == "__main__":
    sys.exit(main())
