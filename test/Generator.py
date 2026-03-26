# UMANS: Unified Microscopic Agent Navigation Simulator
# MIT License
# Copyright (C) 2018-2020  Centre Inria de l'Université de Rennes - Rainbow - Julien Pettré
# 
# Permission is hereby granted, free of charge, to any person obtaining
# a copy of this software and associated documentation files (the
# "Software"), to deal in the Software without restriction, including
# without limitation the rights to use, copy, modify, merge, publish,
# distribute, sublicense, and/or sell copies of the Software, and to
# permit persons to whom the Software is furnished to do so, subject
# to the following conditions:
# 
# The above copyright notice and this permission notice shall be
# included in all copies or substantial portions of the Software.
# 
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
# EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
# OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
# NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
# LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
# ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
# CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
# 
# Contact: crowd_group@inria.fr
# Website: https://project.inria.fr/crowdscience/
# See the file AUTHORS.md for a list of all contributors.

#description: GENERATES XML FILE for OCSR testing

from xml.etree.ElementTree import Element, SubElement, Comment
import xml.etree.ElementTree as ET
from xml.etree import ElementTree
from xml.dom import minidom
from enum import Enum
import math
import re
import Dispositioner



#DATA

#PREDEFINED CONFIGURATIONS
number_of_configurations = 9
class Configurations(Enum):
    CIRCLE_5 = 0
    CIRCLE_10 = 1
    CIRCLE_15 = 2
    CROSSING_1TO1_45 = 3
    CROSSING_1TO1 = 4
    CROSSING_1TO1_PAR = 5
    CROSSING_1TO10_45 = 6
    CROSSING_1TO10 = 7
    CROSSING_1TO10_PAR = 8
    CROSSING_25TO25_PAR = 9
    CROSSING_25TO25 = 10
    ONE_WAY_FLOW = 11
    EXAMPLE_GENERATED = 12
default_configuration = Configurations.CIRCLE_5

#PREDEFINED METHODS
class Methods(Enum):
    Helbing = 0
    PowerLaw = 1
    RVO = 2
    PLEdestrians = 3
    Karamouzas = 4
    Moussaid = 5
    ORCA = 6
    Dutra = 7


default_method = Methods.Helbing

# COMMON data
simulation_time = 0.1
radius = 0.3
pref_speed = 1.3
#OTHER data
max_speed = 1.6
neighbour_distance = 100

file_general_name = "" 

#MODEL SPECIFIC data
Helbing_sf_range = 5

RVO2_time_to_horizon = 2
RVO2_neighbours_distance = 5

PL_time_to_horizon = 3
PL_neighbours_distance = 10
PL_k = 1.5
PL_ksi = 0.54
PL_m = 2
PL_max_speed = 20


# ---------- useful functions -----------------
# ---------------------------------------------
# prettify xml format
def prettify(elem):
    """Return a pretty-printed XML string for the Element.
    """
    #rough_string = ElementTree.tostring(elem, 'utf-8')
    #reparsed = minidom.parseString(rough_string)

    reparsed = minidom.parseString(ElementTree.tostring(elem, 'utf-8'))

    return reparsed.toprettyxml(indent="  ")
# add a line to the beggining of a file
def line_prepender(filename, line):
    with open(filename, 'r+') as f:
        content = f.read()
        f.seek(0, 0)
        f.write(line.rstrip('\r\n') + '\n' + content)
# remove a line from the file filename at position line
def remove_line(filename, line_number):
    """Remove a line from the file at position line_number."""
    with open(filename, "r+") as f:
        lines = f.readlines()
        if line_number > len(lines) - 1:
            return False
        f.seek(0)
        f.writelines(lines[:line_number] + lines[line_number+1:])
        f.truncate()
        return True 


# ------------ main functions -----------------
# ---------------------------------------------
def get_agent_config(selected_configuration):
    """Get agent start and goal positions for a given configuration.
    Returns: (agent_start, agent_goal, constant_velocities, agent_speed=None)
    """
    constant_velocities = True
    agent_speed = None
    
    # Use dictionary for O(1) lookup instead of multiple if statements
    config_data = {
        Configurations.CIRCLE_5: {
            'start': [[5,0], [1.5368,4.758], [-4.0553, 2.9248], [-4.0296,-2.9601], [1.5783, -4.7444]],
            'goal': [[-5,0], [-1.5368,-4.758], [4.0553, -2.9248], [4.0296,2.9601], [-1.5783, 4.7444]]
        },
        Configurations.CIRCLE_10: {
            'start': [[5,0], [4.0425,2.9425], [1.5368,4.758], [-1.5575,4.7512], [-4.0553,2.9248], [-5, -0.0218], [-4.0296,-2.9601], [-1.516,-4.7646], [1.5783,-4.7444], [4.0681, -2.907]],
            'goal': [[-5,0], [-4.0425,-2.9425], [-1.5368,-4.758], [1.5575,-4.7512], [4.0553,-2.9248], [5,0.0218], [4.0296,2.9601], [1.516,4.7646], [-1.5783,4.7444], [-4.0681, 2.907]]
        },
        Configurations.CIRCLE_15: {
            'start': [[5,0], [4.5665,2.0363], [3.3413,3.7916], [1.5368,4.758], [-0.5342,4.9714], [-2.5126,4.3228], [-4.0533,2.9248], [-4.8949,1.0196], [-4.8858,-1.0623], [-4.0296,-2.9061], [-2.4747,-4.3346], [-0.4908,-4.9579], [1.5783,-4.7444], [3.3737,-3.6903], [4.5842,-1.9964]],
            'goal': [[-5,0], [-4.5665,-2.0363], [-3.3413,-3.7916], [-1.5368,-4.758], [0.5342,-4.9714], [2.5126,-4.3228], [4.0533,-2.9248], [4.8949,-1.0196], [4.8858,1.0623], [4.0296,2.9061], [2.4747,4.3346], [0.4908,4.9579], [-1.5783,4.7444], [-3.3737,3.6903], [-4.5842,1.9964]]
        },
    }
    
    # Handle crossing configurations
    if selected_configuration in (Configurations.CROSSING_1TO1_45, Configurations.CROSSING_1TO1, 
                                  Configurations.CROSSING_1TO1_PAR):
        angle45 = math.pi / 4
        angle225 = 5 * math.pi / 4
        cross_pos_x = 5 * math.cos(angle45)
        cross_pos_y = 5 * math.sin(angle45)
        cross_goal_x = 50000 * math.cos(angle225)
        cross_goal_y = 50000 * math.sin(angle225)
        
        if selected_configuration == Configurations.CROSSING_1TO1_45:
            return [[-5,0], [cross_pos_x, cross_pos_y]], [[5,0], [cross_goal_x, cross_goal_y]], True, None
        elif selected_configuration == Configurations.CROSSING_1TO1:
            return [[-5,0], [0,5]], [[5,0], [0,-5]], True, None
        elif selected_configuration == Configurations.CROSSING_1TO1_PAR:
            return [[-5,0], [5,0]], [[5,0], [-5,0]], True, None
    
    # Handle 1TO10 crossing configurations
    if selected_configuration in (Configurations.CROSSING_1TO10_45, Configurations.CROSSING_1TO10, Configurations.CROSSING_1TO10_PAR):
        base_start = [[7.788,-0.2296], [0.9082,-0.7006], [4.4009,0.0814], [4.5742,1.1261], [6.3771,1.3731], 
                      [2.4071,0.5284], [6.9514,-1.296], [2.5479,-0.8279], [3.4446,0.8416], [6.0217,-0.3397]]
        
        if selected_configuration == Configurations.CROSSING_1TO10_45:
            angle45 = math.pi / 4
            angle225 = 5 * math.pi / 4
            cross_pos_x = 5 * math.cos(angle45)
            cross_pos_y = 5 * math.sin(angle45)
            cross_goal_x = 50000 * math.cos(angle225)
            cross_goal_y = 50000 * math.sin(angle225)
            start = base_start + [[cross_pos_x, cross_pos_y]]
            goal = [[-49992.212 + (pos[0]+5), pos[1]] for pos in base_start] + [[cross_goal_x, cross_goal_y]]
        elif selected_configuration == Configurations.CROSSING_1TO10:
            start = base_start + [[0, 5]]
            goal = [[-49992.212 + (pos[0]+5), pos[1]] for pos in base_start] + [[0, -50000]]
        elif selected_configuration == Configurations.CROSSING_1TO10_PAR:
            start = base_start + [[-5, 0]]
            goal = [[-49992.212 + (pos[0]+5), pos[1]] for pos in base_start] + [[50000, 0]]
        return start, goal, True, None
    
    # Handle 25TO25 crossing configurations
    if selected_configuration == Configurations.CROSSING_25TO25_PAR:
        first_group_start = Dispositioner.generate_n_positions_in_range(25, [-11,-8], [-8,8], 1)
        second_group_start = Dispositioner.generate_n_positions_in_range(25, [8,11], [-8,8], 1)
        # Use extend() instead of + for better performance
        start = first_group_start + second_group_start
        goal = (Dispositioner.translate_positions(first_group_start, [50000, 0]) + 
                Dispositioner.translate_positions(second_group_start, [-50000, 0]))
        return start, goal, True, None
    
    if selected_configuration == Configurations.CROSSING_25TO25:
        first_group_start = Dispositioner.generate_n_positions_in_range(25, [-11,-8], [-5,5], 1)
        second_group_start = Dispositioner.generate_n_positions_in_range(25, [-5,5], [8,11], 1)
        start = first_group_start + second_group_start
        goal = (Dispositioner.translate_positions(first_group_start, [50000, 0]) + 
                Dispositioner.translate_positions(second_group_start, [0, -50000]))
        return start, goal, True, None
    
    if selected_configuration == Configurations.ONE_WAY_FLOW:
        number_of_agents = 200
        base_velocity = 1.3
        vel_delta = 0.3
        min_dist = 0.5
        start = Dispositioner.generate_n_positions_in_range(number_of_agents, [-25,-20], [-25,25], min_dist)
        goal = Dispositioner.translate_positions(start, [50000, 0])
        agent_speed = Dispositioner.generate_n_random_velocities_in_range(number_of_agents, [base_velocity - vel_delta, base_velocity + vel_delta])
        return start, goal, False, agent_speed
    
    if selected_configuration == Configurations.EXAMPLE_GENERATED:
        start = Dispositioner.generate_n_positions_in_range(10, [-8,-5], [-8,8], 1)
        goal = Dispositioner.translate_positions(start, [50000, 0])
        return start, goal, True, None
    
    # Default to predefined data if available
    if selected_configuration in config_data:
        data = config_data[selected_configuration]
        return data['start'], data['goal'], True, None
    
    # Fallback
    return [[0,0]], [[1,0]], True, None


def generate_xml(basic_name, selected_configuration, selected_method, testing=False, debug=False):
    """Generate XML scenario file.
    
    Args:
        basic_name: Base name for output file
        selected_configuration: Configurations enum value
        selected_method: Methods enum value
        testing: If True, use basic_name as filename directly
        debug: If True, print debug information
    """
    
    # Get agent configuration
    agent_start, agent_goal, constant_velocities, agent_speed = get_agent_config(selected_configuration)
    
    # name of the file
    if testing:
        file_name = basic_name
    else:
        file_name = basic_name + selected_configuration.name + "_method_" + selected_method.name + ".xml"

    # ~~~~ XML FILE GENERATION ~~~
    # Create root element (will be wrapped later with Simulation)
    world = Element('World')
    
    # policies (sibling to World, not child!)
    policies = Element('Policies')
    
    # Define policy attributes based on method
    policy_attrs = {
        Methods.Helbing: {'id': "0", 'OptimizationMethod': "gradient"},
        Methods.PowerLaw: {'id': "0", 'OptimizationMethod': "gradient"},
        Methods.RVO: {'id': "0", 'OptimizationMethod': "sampling", 'SamplingType': "random", 'SamplingBase': "current velocity", 'SamplingBaseDirection': "unit", 'SamplingAngle': "360", 'RandomSamples': "250", 'SamplingRadius': "maximum acceleration"},
        Methods.PLEdestrians: {'id': "0", 'OptimizationMethod': "sampling", 'SamplingType': "regular", 'SamplingBase': "zero", 'SamplingBaseDirection': "unit", 'SamplingAngle': "360", 'SpeedSamples': "4", 'AngleSamples': "36", 'SamplingRadius': "maximum speed"},
        Methods.Karamouzas: {'id': "0", 'OptimizationMethod': "sampling", 'SamplingType': "regular", 'SamplingBase': "zero", 'SamplingBaseDirection': "preferred velocity", 'SamplingAngle': "180", 'SpeedSamples': "15", 'AngleSamples': "19", 'SamplingRadius': "maximum speed", 'RelaxationTime': "0.5"},
        Methods.Moussaid: {'id': "0", 'OptimizationMethod': "sampling", 'SamplingType': "regular", 'SamplingBase': "zero", 'SamplingBaseDirection': "preferred velocity", 'SamplingAngle': "180", 'SpeedSamples': "5", 'AngleSamples': "19", 'SamplingRadius': "preferred speed", 'RelaxationTime': "0.5"},
        Methods.ORCA: {'id': "0", 'OptimizationMethod': "global"},
        Methods.Dutra: {'id': "0", 'OptimizationMethod': "sampling", 'SamplingType': "regular", 'SamplingBase': "current velocity", 'SamplingBaseDirection': "unit", 'SamplingAngle': "360", 'SpeedSamples': "2", 'AngleSamples': "36", 'SamplingRadius': "maximum acceleration", 'RelaxationTime': "0.5"}
    }
    
    # Define costfunction attributes
    costfunction_attrs = {
        Methods.Helbing: {'name': "SocialForces", 'range': str(neighbour_distance)},
        Methods.PowerLaw: {'name': "PowerLaw", 'range': str(neighbour_distance)},
        Methods.RVO: {'name': "RVO", 'range': str(neighbour_distance)},
        Methods.PLEdestrians: {'name': "PLEdestrians", 't_min': str(1), 't_max': str(2), 'range': str(neighbour_distance)},
        Methods.Karamouzas: {'name': "Karamouzas", 'range': str(neighbour_distance)},
        Methods.Moussaid: {'name': "Moussaid", 'range': str(neighbour_distance)},
        Methods.ORCA: {'name': "ORCA", 'range': str(neighbour_distance)},
        Methods.Dutra: {'name': "TtcaDca", 'sigmaTtca': str(1), 'sigmaDca': str(0.3), 'sigmaAngle_goal': str(2), 'sigmaSpeed_goal': str(2), 'range': str(neighbour_distance)}
    }
    
    # Create policy and costfunction
    policy = SubElement(policies, 'Policy', policy_attrs.get(selected_method, {'id': '0'}))
    SubElement(policy, 'costfunction', costfunction_attrs.get(selected_method, {'name': 'SocialForces'}))
    
    # Agents (sibling to World and Policies, not child!)
    agents = Element('Agents')
    
    # Pre-convert common values to strings once
    rad_str = str(radius)
    pref_speed_str = str(pref_speed)
    max_speed_str = str(max_speed)
    
    # Create agents (use enumerate for better performance)
    if constant_velocities:
        for start_pos, goal_pos in zip(agent_start, agent_goal):
            agent_attrs = {'rad': rad_str, 'pref_speed': pref_speed_str, 'max_speed': max_speed_str}
            agent = SubElement(agents, 'Agent', agent_attrs)
            SubElement(agent, 'pos', {'x': str(start_pos[0]), 'y': str(start_pos[1])})
            SubElement(agent, 'goal', {'x': str(goal_pos[0]), 'y': str(goal_pos[1])})
            SubElement(agent, 'Policy', {'id': "0"})
    else:
        # One way flows with variable speeds
        for start_pos, goal_pos, speed in zip(agent_start, agent_goal, agent_speed):
            agent_attrs = {'rad': rad_str, 'pref_speed': str(speed), 'max_speed': max_speed_str}
            agent = SubElement(agents, 'Agent', agent_attrs)
            SubElement(agent, 'pos', {'x': str(start_pos[0]), 'y': str(start_pos[1])})
            SubElement(agent, 'goal', {'x': str(goal_pos[0]), 'y': str(goal_pos[1])})
            SubElement(agent, 'Policy', {'id': "0"})
    
    # Write XML to file more efficiently
    # Build the complete content in memory with proper structure:
    # <Simulation><World/><Policies>...</Policies><Agents>...</Agents></Simulation>
    from io import StringIO
    
    # Build individual sections
    world_buffer = StringIO()
    ElementTree.ElementTree(world).write(world_buffer, encoding='unicode', method='xml')
    world_str = world_buffer.getvalue()
    world_buffer.close()
    
    policies_buffer = StringIO()
    ElementTree.ElementTree(policies).write(policies_buffer, encoding='unicode', method='xml')
    policies_str = policies_buffer.getvalue()
    policies_buffer.close()
    
    agents_buffer = StringIO()
    ElementTree.ElementTree(agents).write(agents_buffer, encoding='unicode', method='xml')
    agents_str = agents_buffer.getvalue()
    agents_buffer.close()
    
    # Remove XML declarations from individual sections
    if world_str.startswith('<?xml'):
        world_str = world_str.split('\n', 1)[1] if '\n' in world_str else world_str.split('?>', 1)[1]
    if policies_str.startswith('<?xml'):
        policies_str = policies_str.split('\n', 1)[1] if '\n' in policies_str else policies_str.split('?>', 1)[1]
    if agents_str.startswith('<?xml'):
        agents_str = agents_str.split('\n', 1)[1] if '\n' in agents_str else agents_str.split('?>', 1)[1]
    
    # Assemble final XML with correct structure
    final_content = ('<?xml version="1.0" encoding="utf-8"?>\n'
                    '<Simulation delta_time="' + str(simulation_time) + '">\n' +
                    world_str + '\n' +
                    policies_str + '\n' +
                    agents_str + '\n'
                    '</Simulation>')
    
    # Write everything in one go
    with open(file_name, 'w') as f:
        f.write(final_content)
    
    if debug:
        with open(file_name, 'r') as fh:
            print(fh.read())









#------------ MAIN ----------------------------

# ---------- generation examples --------------
# ---------------------------------------------

#0) TEST - Large scenario for benchmarking
#generate_xml("test.xml",Configurations.CROSSING_1TO1, Methods.ORCA, True)

# Benchmark scenarios
generate_xml("benchmark_scenario.xml", Configurations.CROSSING_25TO25_PAR, Methods.Karamouzas, True)
generate_xml("benchmark_large.xml", Configurations.CROSSING_25TO25_PAR, Methods.Karamouzas, True)



#1) ALL
#for config_i in range(0, 11):    
#    selected_configuration = Configurations(config_i)
#    for meth_i in range(0, 8):
#        selected_method = Methods(meth_i)
#        generate_xml(file_general_name,selected_configuration,selected_method)

#2)
#selected_configuration = Configurations.CROSSING_1TO10
#for meth_i in range(0, 7):
#    selected_method = Methods(meth_i)
#    generate_xml(file_general_name,selected_configuration,selected_method)        
    
#selected_configuration = Configurations.CROSSING_1TO10_PAR
#for meth_i in range(0, 7):
#    selected_method = Methods(meth_i)
#    generate_xml(file_general_name,selected_configuration,selected_method)   




#3) 3 METHODS
#ORCA,PowerLaw,RVO 1TO10
#selected_configuration = Configurations.CROSSING_1TO10

#selected_method = Methods.ORCA
#generate_xml(file_general_name,selected_configuration,selected_method)        
    
#selected_method = Methods.PowerLaw
#generate_xml(file_general_name,selected_configuration,selected_method)       

#selected_method = Methods.RVO
#generate_xml(file_general_name,selected_configuration,selected_method)    


#4) CROSSING
#selected_configuration = Configurations.CROSSING_1TO10
#for meth_i in range(0, 8):
#    selected_method = Methods(meth_i)
#    generate_xml(file_general_name,selected_configuration,selected_method)

#selected_configuration = Configurations.CROSSING_1TO10_PAR
#for meth_i in range(0, 8):
#    selected_method = Methods(meth_i)
#    generate_xml(file_general_name,selected_configuration,selected_method)


#5)
#generate_xml("ONE_WAY_FLOW_200_ORCA.xml",Configurations.ONE_WAY_FLOW, Methods.ORCA, True)
#generate_xml("ONE_WAY_FLOW_200_Karamouzas.xml",Configurations.ONE_WAY_FLOW, Methods.Karamouzas, True)
