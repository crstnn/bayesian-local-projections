classdef openblas_lapack < coder.LAPACKCallback
    % Makes the generated C call LAPACK through the LAPACKE interface, provided by OpenBLAS.
    methods (Static)
        function hn = getHeaderFilename()
            hn = 'lapacke.h';
        end
        function updateBuildInfo(buildInfo, ~)
            buildInfo.addLinkFlags('-lopenblas');
        end
    end
end
