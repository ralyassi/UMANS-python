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

import argparse
import sys

# Default values
DEFAULT_DELTATIME = 0.033
DEFAULT_ENDTIME = 100
DEFAULT_AGENT_RADIUS = 0.25
DEFAULT_PREF_SPEED = 1.3
DEFAULT_MAX_SPEED = 1.6
DEFAULT_COSTFUNCTIONS = ["GoalReaching", "TtcaDca", "RandomFunction"]
DEFAULT_COEFFS = [0.5, 1.5, 0.05]
DEFAULT_AGENTS_PER_GROUP = 50
DEFAULT_AGENTS_PER_LANE = 5
DEFAULT_SEPARATION = 1
DEFAULT_POSITION_GROUP1 = [10, 0.1]
DEFAULT_POSITION_GROUP2 = [-10, 0]
DEFAULT_GOAL_GROUP1 = [-10, 0]
DEFAULT_GOAL_GROUP2 = [10, 0]

WORLDTABS = 0
AGENTSTABS = 1
AGENTTABS = 2
AGENTFIELDTABS = 3
POLICIESTABS = 1
POLICYTABS = 2
COSTFUNCTIONTABS = 3


def writeline(f, line):
    f.write(line)
    f.write("\n")

def writetabs(f, numtabs):
    for i in range(numtabs):
        f.write("    ")

def writeAgent(f, radius, prefspeed, maxspeed, pos, goal, policyid):
    writetabs(f, AGENTTABS)
    writeline(f, "<Agent rad=" + '"' + str(radius) + '"' + " pref_speed=" + '"' + str(prefspeed) + '"' + " max_speed=" + '"' + str(maxspeed) + '"' + ">")
    writetabs(f, AGENTFIELDTABS)
    writeline(f, "<pos x=" + '"' + str(pos[0]) + '"' + " y=" + '"' + str(pos[1]) + '"' + "/>")
    writetabs(f, AGENTFIELDTABS)
    writeline(f, "<goal x=" + '"' + str(goal[0]) + '"' + " y=" + '"' + str(goal[1]) + '"' + "/>")
    writetabs(f, AGENTFIELDTABS)
    writeline(f, "<Policy id=" + '"' + str(policyid) + '"' + "/>")
    writetabs(f, AGENTTABS)
    writeline(f, "</Agent>")

def writeGroupOfAgents(f, agentspergroup, agentsperlane, separation, position, goalposition, agent_radius, agent_pref_speed, agent_max_speed, policyid):
    for i in range(0, agentspergroup):
        posx = (i / agentsperlane)*separation + position[0]
        posy = (i % agentsperlane)*separation + position[1]
        goalx = (i / agentsperlane)*separation + goalposition[0]
        goaly = (i % agentsperlane)*separation + goalposition[1]
        writeAgent(f, agent_radius, agent_pref_speed, agent_max_speed, [posx,posy], [goalx,goaly], policyid)


def writePolicy(f, policyid, costfunctions, coeffs):
    if(len(costfunctions) != len(coeffs)):
        raise Exception("Array length mismatch.")
    writetabs(f, POLICYTABS)
    writeline(f, "<Policy id=" + '"' + str(policyid) + '"' + " OptimizationMethod=\"gradient\">")
    for i in range(0, len(coeffs)):
        cf = costfunctions[i]
        c = coeffs[i]
        writetabs(f, COSTFUNCTIONTABS)
        writeline(f, "<costfunction name=" + '"' + str(cf) + '"' + " coeff=" + '"' + str(c) + '"' + "/>")
    writetabs(f, POLICYTABS)
    writeline(f, "</Policy>")


def generate_config(output_file, delta_time, end_time, agent_radius, pref_speed, max_speed,
                    costfunctions, coeffs, num_agents_per_group, agents_per_lane, separation,
                    pos_group1, pos_group2, goal_group1, goal_group2):
    """Generate configuration XML file with specified parameters."""
    f = open(output_file, "w+")
    writeline(f, """<?xml version="1.0" encoding="utf-8"?>""")
    writeline(f, """<Simulation delta_time=""" + '"' + str(delta_time) + '"' + """ end_time=""" + '"' + str(end_time) + '"' + """/>""")

    writeline(f, "<World>")
    #policy
    writetabs(f, POLICIESTABS)
    writeline(f, "<Policies>")

    writePolicy(f, 0, costfunctions, coeffs)

    writetabs(f, POLICIESTABS)
    writeline(f, "</Policies>")

    #agents
    writetabs(f, AGENTSTABS)
    writeline(f, "<Agents>")

    #lane1
    writeGroupOfAgents(f, num_agents_per_group, agents_per_lane, separation, pos_group1, goal_group1, agent_radius, pref_speed, max_speed, 0)

    #lane2
    writeGroupOfAgents(f, num_agents_per_group, agents_per_lane, separation, pos_group2, goal_group2, agent_radius, pref_speed, max_speed, 0)

    writetabs(f, AGENTSTABS)
    writeline(f, "</Agents>")
    writeline(f, "</World>")

    f.close()
    print(f"Configuration file generated: {output_file}")


def interactive_mode():
    """Interactive mode that prompts the user for all parameters."""
    print("\n=== UMANS Configuration Generator - Interactive Mode ===\n")
    
    # Output file
    output_file = input(f"Output file [config.xml]: ").strip() or "config.xml"
    
    print("\n--- Simulation Parameters ---")
    delta_time = float(input(f"Delta time [{DEFAULT_DELTATIME}]: ") or DEFAULT_DELTATIME)
    end_time = float(input(f"End time [{DEFAULT_ENDTIME}]: ") or DEFAULT_ENDTIME)
    
    print("\n--- Agent Parameters ---")
    radius = float(input(f"Agent radius [{DEFAULT_AGENT_RADIUS}]: ") or DEFAULT_AGENT_RADIUS)
    pref_speed = float(input(f"Preferred speed [{DEFAULT_PREF_SPEED}]: ") or DEFAULT_PREF_SPEED)
    max_speed = float(input(f"Maximum speed [{DEFAULT_MAX_SPEED}]: ") or DEFAULT_MAX_SPEED)
    
    print("\n--- Group Parameters ---")
    num_agents = int(input(f"Number of agents per group [{DEFAULT_AGENTS_PER_GROUP}]: ") or DEFAULT_AGENTS_PER_GROUP)
    agents_per_lane = int(input(f"Agents per lane [{DEFAULT_AGENTS_PER_LANE}]: ") or DEFAULT_AGENTS_PER_LANE)
    separation = float(input(f"Separation between agents [{DEFAULT_SEPARATION}]: ") or DEFAULT_SEPARATION)
    
    print("\n--- Positions (Group 1) ---")
    pos_str = input(f"Initial position [10 0.1]: ").strip()
    pos_group1 = list(map(float, pos_str.split())) if pos_str else DEFAULT_POSITION_GROUP1
    
    goal_str = input(f"Goal position [-10 0]: ").strip()
    goal_group1 = list(map(float, goal_str.split())) if goal_str else DEFAULT_GOAL_GROUP1
    
    print("\n--- Positions (Group 2) ---")
    pos_str = input(f"Initial position [-10 0]: ").strip()
    pos_group2 = list(map(float, pos_str.split())) if pos_str else DEFAULT_POSITION_GROUP2
    
    goal_str = input(f"Goal position [10 0]: ").strip()
    goal_group2 = list(map(float, goal_str.split())) if goal_str else DEFAULT_GOAL_GROUP2
    
    print("\n--- Cost Functions ---")
    costfunctions_str = input(f"Cost functions [GoalReaching TtcaDca RandomFunction]: ").strip()
    costfunctions = costfunctions_str.split() if costfunctions_str else DEFAULT_COSTFUNCTIONS
    
    coeffs_str = input(f"Coefficients [0.5 1.5 0.05]: ").strip()
    coeffs = list(map(float, coeffs_str.split())) if coeffs_str else DEFAULT_COEFFS
    
    # Validate
    if len(costfunctions) != len(coeffs):
        print("ERROR: Number of costfunctions must match number of coefficients")
        return
    
    # Generate the configuration
    generate_config(
        output_file=output_file,
        delta_time=delta_time,
        end_time=end_time,
        agent_radius=radius,
        pref_speed=pref_speed,
        max_speed=max_speed,
        costfunctions=costfunctions,
        coeffs=coeffs,
        num_agents_per_group=num_agents,
        agents_per_lane=agents_per_lane,
        separation=separation,
        pos_group1=pos_group1,
        pos_group2=pos_group2,
        goal_group1=goal_group1,
        goal_group2=goal_group2
    )


def main():
    parser = argparse.ArgumentParser(description='Generate UMANS configuration XML file')
    
    # Interactive mode
    parser.add_argument('-i', '--interactive', action='store_true',
                        help='Interactive mode (prompts for all parameters)')
    
    # Output file
    parser.add_argument('-o', '--output', type=str, default='config.xml',
                        help='Output configuration file (default: config.xml)')
    
    # Simulation parameters
    parser.add_argument('--delta-time', type=float, default=DEFAULT_DELTATIME,
                        help=f'Time delta for simulation (default: {DEFAULT_DELTATIME})')
    parser.add_argument('--end-time', type=float, default=DEFAULT_ENDTIME,
                        help=f'End time of simulation (default: {DEFAULT_ENDTIME})')
    
    # Agent parameters
    parser.add_argument('--radius', type=float, default=DEFAULT_AGENT_RADIUS,
                        help=f'Agent radius (default: {DEFAULT_AGENT_RADIUS})')
    parser.add_argument('--pref-speed', type=float, default=DEFAULT_PREF_SPEED,
                        help=f'Preferred speed (default: {DEFAULT_PREF_SPEED})')
    parser.add_argument('--max-speed', type=float, default=DEFAULT_MAX_SPEED,
                        help=f'Maximum speed (default: {DEFAULT_MAX_SPEED})')
    
    # Group parameters
    parser.add_argument('--num-agents', type=int, default=DEFAULT_AGENTS_PER_GROUP,
                        help=f'Number of agents per group (default: {DEFAULT_AGENTS_PER_GROUP})')
    parser.add_argument('--agents-per-lane', type=int, default=DEFAULT_AGENTS_PER_LANE,
                        help=f'Agents per lane (default: {DEFAULT_AGENTS_PER_LANE})')
    parser.add_argument('--separation', type=float, default=DEFAULT_SEPARATION,
                        help=f'Separation between agents (default: {DEFAULT_SEPARATION})')
    
    # Positions
    parser.add_argument('--pos-group1', type=float, nargs=2, default=DEFAULT_POSITION_GROUP1,
                        help=f'Initial position group 1 (default: {DEFAULT_POSITION_GROUP1})')
    parser.add_argument('--pos-group2', type=float, nargs=2, default=DEFAULT_POSITION_GROUP2,
                        help=f'Initial position group 2 (default: {DEFAULT_POSITION_GROUP2})')
    parser.add_argument('--goal-group1', type=float, nargs=2, default=DEFAULT_GOAL_GROUP1,
                        help=f'Goal position group 1 (default: {DEFAULT_GOAL_GROUP1})')
    parser.add_argument('--goal-group2', type=float, nargs=2, default=DEFAULT_GOAL_GROUP2,
                        help=f'Goal position group 2 (default: {DEFAULT_GOAL_GROUP2})')
    
    # Cost functions
    parser.add_argument('--costfunctions', type=str, nargs='+', default=DEFAULT_COSTFUNCTIONS,
                        help=f'Cost functions (default: {DEFAULT_COSTFUNCTIONS})')
    parser.add_argument('--coeffs', type=float, nargs='+', default=DEFAULT_COEFFS,
                        help=f'Coefficients for cost functions (default: {DEFAULT_COEFFS})')
    
    args = parser.parse_args()
    
    # If interactive mode, run that instead
    if args.interactive:
        interactive_mode()
        return
    
    # Validate that costfunctions and coeffs have the same length
    if len(args.costfunctions) != len(args.coeffs):
        parser.error("Number of costfunctions must match number of coefficients")
    
    # Generate the configuration
    generate_config(
        output_file=args.output,
        delta_time=args.delta_time,
        end_time=args.end_time,
        agent_radius=args.radius,
        pref_speed=args.pref_speed,
        max_speed=args.max_speed,
        costfunctions=args.costfunctions,
        coeffs=args.coeffs,
        num_agents_per_group=args.num_agents,
        agents_per_lane=args.agents_per_lane,
        separation=args.separation,
        pos_group1=args.pos_group1,
        pos_group2=args.pos_group2,
        goal_group1=args.goal_group1,
        goal_group2=args.goal_group2
    )


if __name__ == '__main__':
    main()
