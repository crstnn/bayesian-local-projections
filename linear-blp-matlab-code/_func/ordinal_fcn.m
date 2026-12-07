function s = ordinal_fcn(n)
%ORDINAL_FCN  1 -> '1st', 2 -> '2nd', 3 -> '3rd', 5 -> '5th', 13 -> '13th', 22 -> '22nd'
suffix = 'th';
if mod(n,100) < 11 || mod(n,100) > 13
    switch mod(n,10)
        case 1, suffix = 'st';
        case 2, suffix = 'nd';
        case 3, suffix = 'rd';
    end
end
s = sprintf('%d%s', n, suffix);
end
