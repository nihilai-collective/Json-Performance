
----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4868.17 | 0.0401331 | 807.323ms | 4669 | 1280 | 172.477 | 914.657 | 0.197612 | 1.09412 | 4.92846 | 0.735918 | 0.00101802 | 1.47248e-05 | 1.33862e-06 | 1(Win) | true |
| simdjson (ondemand) | 4392.63 | 0.0874467 | 819.876ms | 4669 | 1280 | 1005.76 | 1013.68 | 0.0749691 | 1.20649 | 5.52966 | 0.697794 | 0.000923143 | 1.63981e-05 | 3.34654e-07 | 2(Loss) | true |
