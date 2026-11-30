
----
### Random Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12718.9 | 0.136285 | 755.484ms | 5094 | 320 | 86.7094 | 381.953 | 0.144605 | 0.447727 | 1.70554 | 0.232234 | 0.000196923 | 1.90175e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 8489.72 | 0.230541 | 775.224ms | 5094 | 4890 | 8510.11 | 572.223 | 0.36605 | 0.646992 | 2.4097 | 0.344916 | 0.000197032 | 4.05465e-05 | 1.73828e-05 | 2(Loss) | true |
| Glaze | 4355.5 | 0.0889057 | 835.057ms | 5094 | 2560 | 2517.34 | 1115.38 | 0.343303 | 1.21907 | 5.15234 | 0.827444 | 0.000197 | 5.43685e-05 | 1.2346e-05 | 3(Loss) | true |
