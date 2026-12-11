function cmd = python_cmd(script)
%PYTHON_CMD  Shell command that runs one of the repository's Python scripts.
%
%   cmd = PYTHON_CMD(script) for use with system(). The interpreter is
%   BLP_PYTHON if set (npm run codegen sets it to the backend's virtualenv),
%   otherwise "python" on Windows and "python3" on macOS and Linux, where
%   "python" often doesn't exist. Both paths are quoted, so spaces are fine
%   (MATLAB's system() keeps the quotes intact on Windows too).

py = getenv('BLP_PYTHON');
if isempty(py)
    if ispc
        py = 'python';
    else
        py = 'python3';
    end
end
cmd = sprintf('"%s" "%s"', py, script);
end
