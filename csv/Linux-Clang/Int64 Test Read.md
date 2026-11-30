
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 1903.33 | 0.0298657 | 773.696ms | 1313 | 2560 | 98.8297 | 657.887 | 0.108181 | 2.85747 | 10.7738 | 2.64737 | 0.00111089 | 6.57488e-05 | 4.76009e-06 | 1(Win) | true |
| simdjson (stage-1) | 1046.02 | 0.0454143 | 828.667ms | 1313 | 2560 | 756.618 | 1197.09 | 0.0257201 | 5.07741 | 23.1013 | 5.15918 | 0.00161159 | 4.61134e-05 | 7.43764e-06 | 2(Loss) | true |
