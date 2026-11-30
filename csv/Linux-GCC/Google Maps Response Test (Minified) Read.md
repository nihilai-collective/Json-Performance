
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10213.9 | 0.0746321 | 820.665ms | 11812 | 320 | 216.802 | 1102.89 | 0.0209633 | 0.522614 | 2.52565 | 0.175669 | 8.49242e-05 | 1.0847e-05 | 2.64561e-07 | 1(Win) | true |
| simdjson (stage-1) | 9673.62 | 0.0518905 | 825.822ms | 11812 | 2560 | 934.727 | 1164.49 | 0.062701 | 0.550349 | 2.81519 | 0.117085 | 8.56187e-05 | 1.12439e-05 | 2.71175e-06 | 2(Loss) | true |
