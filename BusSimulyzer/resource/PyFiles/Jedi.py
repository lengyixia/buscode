"""
Experimental Jedi Completions fetcher
"""
import time
import jedi
jedi.preload_module(['os', 're', 'sys', 'subprocess'])

def get_completions(source, row, col, script_path=""):
    completions = []
    if (source[-1] == '$' or source[-1] == ':'):
        return []
    script = jedi.Script(source, path = script_path)
    completion_objects = script.complete(row, col)
    for x in completion_objects:
        if (x.type == 'function'):
            sigs = x.get_signatures()
            if len(sigs) != 0:
                for sig in sigs:
                    completions.append(sig.to_string())
            else:
                completions.append(x.name)
        else:
            completions.append(x.name)
    return tuple(completions)
