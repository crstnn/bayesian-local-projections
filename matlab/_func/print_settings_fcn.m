function print_settings_fcn(output, o)
%PRINT_SETTINGS_FCN  Writes every setting in struct o to file id output, one
%   per line: scalars and short vectors in full, strings as text, and data
%   matrices (controls, dummies) by their size. Used by blp_report.m and
%   blp_regimes_report.m.
names = fieldnames(o);
for i = 1:numel(names)
    v = o.(names{i});
    if ischar(v)
        txt = v;
    elseif isempty(v)
        txt = '[]';
    elseif (isnumeric(v) || islogical(v)) && numel(v) <= 10
        txt = mat2str(double(v(:)'), 6);
    else
        txt = sprintf('%d x %d matrix', size(v,1), size(v,2));
    end
    fprintf(output, '        %-26s %s\n', names{i}, txt);
end
end
