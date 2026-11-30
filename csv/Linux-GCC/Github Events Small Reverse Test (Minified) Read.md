
----
### Github Events Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 927.191 | 0.124733 | 891.701ms | 1691 | 40 | 188.267 | 1739.3 | 0.0689457 | 5.57315 | 20.2708 | 3.96807 | 0.00189237 | 5.91366e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 712.964 | 0.042175 | 949.926ms | 1691 | 1280 | 1164.86 | 2261.91 | 0.130664 | 7.35106 | 27.5991 | 5.38498 | 0.00557316 | 0.000122431 | 5.17445e-05 | 2(Loss) | true |
