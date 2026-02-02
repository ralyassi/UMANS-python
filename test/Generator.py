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
    top = Element('World')
    
    # policies
    policies = SubElement(top, 'Policies')
    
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
    
    # Agents dispositions
    agents = SubElement(top, 'Agents')
    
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
    version_line = '<?xml version="1.0" encoding="utf-8"?>\n'
    
    with open(file_name, 'w') as f:
        f.write(version_line)
        # Use ElementTree to write directly (faster than prettify)
        ElementTree.ElementTree(top).write(f, encoding='unicode')
    
    # Add Simulation line at the beginning
    with open(file_name, 'r+') as f:
        content = f.read()
        f.seek(0, 0)
        f.write('<?xml version="1.0" encoding="utf-8"?>\n<Simulation delta_time="' + str(simulation_time) + '">\n' + content.replace('<?xml version="1.0" encoding="utf-8"?>\n', '') + '\n</Simulation>')
    
    if debug:
        with open(file_name, 'r') as fh:
            print(fh.read())
        
        #name of the file
        if(testing):
            file_name = basic_name
        else:
            file_name = basic_name + selected_configuration.name +"_method_"+ selected_method.name + ".xml"



        #~~~~ XML FILE GENERATION ~~~  
        top = Element('World')
        #policies 
        policies = SubElement(top, 'Policies')
        
        #0)Helbing: Social Forces
        if(selected_method == Methods.Helbing): 
            policy = SubElement(policies, 'Policy', {'id':"0",'OptimizationMethod':"gradient"})
            costfunction = SubElement(policy, 'costfunction', {'name':"SocialForces",'range':str(neighbour_distance)})
        
        #1)PowerLaw: 
        if (selected_method == Methods.PowerLaw): 
            policy = SubElement(policies, 'Policy', {'id':"0", 'OptimizationMethod':"gradient"})
            costfunction = SubElement(policy, 'costfunction', {'name':"PowerLaw",'range':str(neighbour_distance)})
        
        #2)RVO
        if (selected_method == Methods.RVO): 
            policy = SubElement(policies, 'Policy', {'id':"0", 'OptimizationMethod':"sampling", 'SamplingType':"random", 'SamplingBase':"current velocity", 'SamplingBaseDirection':"unit", 'SamplingAngle':"360", 'RandomSamples':"250", 'SamplingRadius':"maximum acceleration"})
            costfunction = SubElement(policy, 'costfunction', {'name':"RVO",'range':str(neighbour_distance)})
        
        #3)PLEdestrians
        if (selected_method == Methods.PLEdestrians): 
            policy = SubElement(policies, 'Policy', {'id':"0", 'OptimizationMethod':"sampling", 'SamplingType':"regular", 'SamplingBase':"zero", 'SamplingBaseDirection':"unit", 'SamplingAngle':"360", 'SpeedSamples':"4", 'AngleSamples':"36", 'SamplingRadius':"maximum speed"})
            costfunction = SubElement(policy, 'costfunction', {'name':"PLEdestrians",'t_min':str(1),'t_max':str(2),'range':str(neighbour_distance)})
        
        #4)Karamouzas
        if (selected_method == Methods.Karamouzas): 
            policy = SubElement(policies, 'Policy', {'id':"0", 'OptimizationMethod':"sampling", 'SamplingType':"regular", 'SamplingBase':"zero", 'SamplingBaseDirection':"preferred velocity", 'SamplingAngle':"180", 'SpeedSamples':"15", 'AngleSamples':"19", 'SamplingRadius':"maximum speed", 'RelaxationTime':"0.5"})
            costfunction = SubElement(policy, 'costfunction', {'name':"Karamouzas",'range':str(neighbour_distance)})
        
        #5)Moussaid
        if (selected_method == Methods.Moussaid): 
            policy = SubElement(policies, 'Policy', {'id':"0", 'OptimizationMethod':"sampling", 'SamplingType':"regular", 'SamplingBase':"zero", 'SamplingBaseDirection':"preferred velocity", 'SamplingAngle':"180", 'SpeedSamples':"5", 'AngleSamples':"19", 'SamplingRadius':"preferred speed", 'RelaxationTime':"0.5"})
            costfunction = SubElement(policy, 'costfunction', {'name':"Moussaid",'range':str(neighbour_distance)})  
        
        #6)ORCA
        if (selected_method == Methods.ORCA): 
            policy = SubElement(policies, 'Policy', {'id':"0",'OptimizationMethod':"global"})
            costfunction = SubElement(policy, 'costfunction', {'name':"ORCA",'range':str(neighbour_distance)})

        #7)Dutra
        if (selected_method == Methods.Dutra): 
            policy = SubElement(policies, 'Policy', {'id':"0", 'OptimizationMethod':"sampling", 'SamplingType':"regular", 'SamplingBase':"current velocity", 'SamplingBaseDirection':"unit", 'SamplingAngle':"360", 'SpeedSamples':"2", 'AngleSamples':"36", 'SamplingRadius':"maximum acceleration", 'RelaxationTime':"0.5"})
            costfunction = SubElement(policy, 'costfunction', {'name':"TtcaDca", 'sigmaTtca':str(1),'sigmaDca':str(0.3), 'sigmaAngle_goal':str(2), 'sigmaSpeed_goal':str(2),'range':str(neighbour_distance)})           



        #Agents dispositions
        agents = SubElement(top, 'Agents')

        # 1) CIRCLES 
        if(selected_configuration == Configurations.CIRCLE_5):
            agent_start = [[5,0], [1.5368,4.758], [-4.0553, 2.9248], [-4.0296,-2.9601], [1.5783, -4.7444]]
            agent_goal = [[-5,0], [-1.5368,-4.758], [4.0553, -2.9248], [4.0296,2.9601], [-1.5783, 4.7444]]
        if(selected_configuration == Configurations.CIRCLE_10):
            agent_start = [[5,0], [4.0425,2.9425], [1.5368,4.758], [-1.5575,4.7512], [-4.0553,2.9248], [-5, -0.0218], [-4.0296,-2.9601], [-1.516,-4.7646], [1.5783,-4.7444], [4.0681, -2.907] ]
            agent_goal =  [[-5,0], [-4.0425,-2.9425], [-1.5368,-4.758], [1.5575,-4.7512], [4.0553,-2.9248], [5,0.0218], [4.0296,2.9601], [1.516,4.7646], [-1.5783,4.7444], [-4.0681, 2.907] ]
        if(selected_configuration == Configurations.CIRCLE_15):
            agent_start = [[5,0], [4.5665,2.0363], [3.3413,3.7916], [1.5368,4.758], [-0.5342,4.9714], [-2.5126,4.3228], [-4.0533,2.9248], [-4.8949,1.0196], [-4.8858,-1.0623], [-4.0296,-2.9061], [-2.4747,-4.3346], [-0.4908,-4.9579], [1.5783,-4.7444], [3.3737,-3.6903], [4.5842,-1.9964] ]
            agent_goal =  [[-5,0], [-4.5665,-2.0363], [-3.3413,-3.7916], [-1.5368,-4.758], [0.5342,-4.9714], [2.5126,-4.3228], [4.0533,-2.9248], [4.8949,-1.0196], [4.8858,1.0623], [4.0296,2.9061], [2.4747,4.3346], [0.4908,4.9579], [-1.5783,4.7444], [-3.3737,3.6903], [-4.5842,1.9964] ]
        
        # 2) CROSSINGS 
        angle45 = (math.pi/4)
        angle225 = 5*(math.pi/4)
        cross_pos_x = 5*math.cos(angle45)
        cross_pos_y = 5*math.sin(angle45)
        cross_goal_x = 50000*math.cos(angle225)
        cross_goal_y = 50000*math.sin(angle225)
        if(selected_configuration == Configurations.CROSSING_1TO10_45):
                agent_start = [[7.788,-0.2296], [0.9082,-0.7006], [4.4009,0.0814], [4.5742,1.1261], [6.3771,1.3731], [2.4071,0.5284], [6.9514,-1.296], [2.5479,-0.8279], [3.4446,0.8416], [6.0217,-0.3397], [cross_pos_x, cross_pos_y] ]
                agent_goal =  [[-49992.212,-0.2296], [-49999.0918,-0.7006], [-49995.5991,0.0814], [-49995.5991,1.1261], [-49993.6229,1.3731], [-49997.5929,0.5284], [-49993.0486,-1.296], [-49997.4521,-0.8279], [-49996.5554,0.8416], [-49993.9783,-0.3397], [cross_goal_x,cross_goal_y] ]
        if(selected_configuration == Configurations.CROSSING_1TO10):
                agent_start = [[7.788,-0.2296], [0.9082,-0.7006], [4.4009,0.0814], [4.5742,1.1261], [6.3771,1.3731], [2.4071,0.5284], [6.9514,-1.296], [2.5479,-0.8279], [3.4446,0.8416], [6.0217,-0.3397], [0, 5] ]
                agent_goal =  [[-49992.212,-0.2296], [-49999.0918,-0.7006], [-49995.5991,0.0814], [-49995.5991,1.1261], [-49993.6229,1.3731], [-49997.5929,0.5284], [-49993.0486,-1.296], [-49997.4521,-0.8279], [-49996.5554,0.8416], [-49993.9783,-0.3397], [0,-50000] ]
        if(selected_configuration == Configurations.CROSSING_1TO10_PAR):
            agent_start = [[7.788,-0.2296], [0.9082,-0.7006], [4.4009,0.0814], [4.5742,1.1261], [6.3771,1.3731], [2.4071,0.5284], [6.9514,-1.296], [2.5479,-0.8279], [3.4446,0.8416], [6.0217,-0.3397], [-5, 0] ]
            agent_goal =  [[-49992.212,-0.2296], [-49999.0918,-0.7006], [-49995.5991,0.0814], [-49995.5991,1.1261], [-49993.6229,1.3731], [-49997.5929,0.5284], [-49993.0486,-1.296], [-49997.4521,-0.8279], [-49996.5554,0.8416], [-49993.9783,-0.3397], [50000,0] ]
        if(selected_configuration == Configurations.CROSSING_1TO1_45):
            agent_start = [[-5,0],  [cross_pos_x,cross_pos_y]]
            agent_goal =  [[5,0], [cross_goal_x,cross_goal_y]]
        if(selected_configuration == Configurations.CROSSING_1TO1):
            agent_start = [[-5,0],  [0,5]]
            agent_goal =  [[5,0], [0,-5]]
        if(selected_configuration == Configurations.CROSSING_1TO1_PAR):
            agent_start = [[-5,0],  [5,0]]
            agent_goal =  [[5,0], [-5,0]]

        #3) GENERATED
        if(selected_configuration == Configurations.CROSSING_25TO25_PAR):
            first_group_start = Dispositioner.generate_n_positions_in_range(25,[-11,-8],[-8,8],1)
            second_group_start = Dispositioner.generate_n_positions_in_range(25,[8,11],[-8,8],1)
            agent_start = first_group_start + second_group_start
            first_group_goal = Dispositioner.translate_positions(first_group_start, [50000, 0])
            second_group_goal = Dispositioner.translate_positions(second_group_start, [-50000, 0])
            agent_goal =  first_group_goal + second_group_goal
        if(selected_configuration == Configurations.CROSSING_25TO25):
            first_group_start = Dispositioner.generate_n_positions_in_range(25,[-11,-8],[-5,5],1)
            second_group_start = Dispositioner.generate_n_positions_in_range(25,[-5,5],[8,11],1)
            agent_start = first_group_start + second_group_start
            first_group_goal = Dispositioner.translate_positions(first_group_start, [50000, 0])
            second_group_goal = Dispositioner.translate_positions(second_group_start, [0, -50000])
            agent_goal =  first_group_goal + second_group_goal

        #3b) GENERATED with RANDOM VELOCITIES
        if(selected_configuration == Configurations.ONE_WAY_FLOW):
            print("here ")
            constant_velocities = False
            number_of_agents = 200
            base_velocity = 1.3
            vel_delta = 0.3
            min_dist = 0.5
            agent_start = Dispositioner.generate_n_positions_in_range(number_of_agents,[-25,-20],[-25,25],min_dist)         
            agent_goal =  Dispositioner.translate_positions(agent_start, [50000, 0])
            agent_speed = Dispositioner.generate_n_random_velocities_in_range(number_of_agents, [base_velocity - vel_delta, base_velocity + vel_delta])
            print("here and number of agent_speed :" + str(len(agent_speed)) )

        #4) DEFAULT GENERATED
        if(selected_configuration == Configurations.EXAMPLE_GENERATED):
            agent_start = Dispositioner.generate_n_positions_in_range(10,[-8,-5],[-8,8],1)
            first_group_goal = Dispositioner.translate_positions(first_group_start, [50000, 0])
            second_group_goal = Dispositioner.translate_positions(second_group_start, [-50000, 0])
            agent_goal =  first_group_goal + second_group_goal


        if(constant_velocities): 
            for ag_i in range(0,len(agent_start)):
                agent = SubElement(agents, 'Agent', {'rad':str(radius), 'pref_speed':str(pref_speed), 'max_speed':str(max_speed)})
                pos = SubElement(agent, 'pos', {'x':str(agent_start[ag_i][0]),'y':str(agent_start[ag_i][1])})
                goal = SubElement(agent, 'goal', {'x':str(agent_goal[ag_i][0]),'y':str(agent_goal[ag_i][1])})
                poly = SubElement(agent, 'Policy', {'id':"0"})
        else: #one way flows
            print("here and number of agent_speed :" + str(len(agent_speed)) )
            for ag_i in range(0,len(agent_start)):
                agent = SubElement(agents, 'Agent', {'rad':str(radius), 'pref_speed':str(agent_speed[ag_i]), 'max_speed':str(max_speed)})
                pos = SubElement(agent, 'pos', {'x':str(agent_start[ag_i][0]),'y':str(agent_start[ag_i][1])})
                goal = SubElement(agent, 'goal', {'x':str(agent_goal[ag_i][0]),'y':str(agent_goal[ag_i][1])})
                poly = SubElement(agent, 'Policy', {'id':"0"})

        #file generation
        with open(file_name, 'w') as fh1:
            fh1.write(prettify(top))
            fh1.close()

        #lines modifications 
        version_name = '<?xml version="1.0" encoding="utf-8"?>'
        subject_name = '<Simulation delta_time="'+ str(simulation_time) +'"/>'
        remove_line(file_name,0)
        line_prepender(file_name, version_name + '\n' + subject_name)

        #print results
        with open(file_name, 'r') as fh3:
            print(fh3.read())









#------------ MAIN ----------------------------

# ---------- generation examples --------------
# ---------------------------------------------

#0) TEST - Large scenario for benchmarking
#generate_xml("test.xml",Configurations.CROSSING_1TO1, Methods.ORCA, True)

# Large benchmark scenario
generate_xml("benchmark_scenario.xml", Configurations.CROSSING_25TO25_PAR, Methods.Karamouzas, True)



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
