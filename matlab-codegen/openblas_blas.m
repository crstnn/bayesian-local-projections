classdef openblas_blas < coder.BLASCallback
    % Makes the generated C call BLAS through the CBLAS interface, provided by OpenBLAS.
    methods (Static)
        function updateBuildInfo(buildInfo, ~)
            buildInfo.addLinkFlags('-lopenblas');
        end
        function hn = getHeaderFilename()
            hn = 'cblas.h';
        end
        function t = getBLASIntTypeName()
            t = 'int';
        end
    end
end
