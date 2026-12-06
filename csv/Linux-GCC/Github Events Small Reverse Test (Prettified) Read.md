
----
### Github Events Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1079.08 | 0.0460591 | 913.013ms | 2158 | 2560 | 1975.45 | 1907.2 | 0.0913491 | 4.85814 | 17.2896 | 3.40686 | 0.0021745 | 6.71556e-05 | 1.01367e-05 | 1(Win) | true |
| simdjson (ondemand) | 909.405 | 0.0466288 | 943.964ms | 2158 | 2560 | 2850.6 | 2263.05 | 0.0229864 | 5.76681 | 22.0301 | 4.2734 | 0.0017026 | 0.000128338 | 4.61582e-05 | 2(Loss) | true |
