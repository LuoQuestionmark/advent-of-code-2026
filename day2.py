def waypoint_interval(start,end):
    waypoints = ['r', 'o', 'y', 'g', 'b', 'v']
    if (start not in waypoints) or (end not in waypoints):
        raise RuntimeError(f"invalid input start = {start} or end = {end}")
    s_index = waypoints.index(start)
    e_index = waypoints.index(end)

    if s_index < e_index:
        return e_index - s_index
    else:
        return e_index - s_index + len(waypoints)

def waypoint_distance(waypoints):
    distance = 0
    current = 'r'

    for w in waypoints:
        distance += waypoint_interval(current, w)
        current = w

    return distance

actual_waypoints = "bobbvyororrybbyyyyvvbrobrborrbrybvbbryryrobbryvboyvyrbrbvbyryvvrrbrrybbryryyobrrvrvrbrbyoybbrryoroyvvyyyvyyyyyybyrrrbyvroryyybyyybbybyovyvyyryrrobryvryryyyrryrooyoborvyvrvryrrrryrbrrrybryvrrryryborvrvyvryobryrroroyrryoobvyborybryyoybryoybyrororbyorrbroybbrvybryyyoryryoyrroyorvryoyvyroorrrrobrvvrobvbryyobrobbryyybrrvybrrryryybovorrbryorbrorobbrbbyoybvooyvrvrbyobrrybyyoybrrvryvobborvbrbbybvryrbbrryyyorvoyorbrbyybbyrrbyobybvvobbbrorrbvvrrybbyobvvyvoybyyryorboyybrroorrbrrrbbyvbyrrbobybryvorryoyrrvrryrrrrbbvvryyrrvybbbyybbrbyyvoyyobryybvoyyyrbyvorryyrybvbbyyovyyyoovrobrbyooryybybbrbyryrbbrybyyvyyrrbrbbbbbybyrbroyyyobyrrrbvrbrrvvbboyrbyyrvbovrrrvryyrryybryyorrvyborbbyoyoyyyrvrryyybbyrvvorybryyvbobrbyyrrybybvobbyyryoyyybbyooryrovrrvbvvrovoybyvybyryyyvyrbyyyrobrbbyrybybboyyyrryovoyybrrrroyoyoybryybryrryrrborrrvvrbobrybrvrvvyyrrvobyryyyryborryyvybobryybvrbvvyyorrryvyybrobyyyryrbbrybrbbyrryybryrrvbroryyorrryyyoyvbovoybyvbryvbyvybbrbyrborrbbvryvorrbybbrvorbbyrrovrroybyrob"

def waypoint_rearrange(original):
    def wp_to_key(waypoint):
        if waypoint is 'r':
            return 6
        elif waypoint is 'o':
            return 1
        elif waypoint is 'y':
            return 2
        elif waypoint is 'g':
            return 3
        elif waypoint is 'b':
            return 4
        elif waypoint is 'v':
            return 5
        else:
            return -1

    return sorted(original, key=wp_to_key)

print(waypoint_distance(actual_waypoints))
