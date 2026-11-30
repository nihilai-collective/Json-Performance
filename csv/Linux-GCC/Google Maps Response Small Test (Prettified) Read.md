
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2713.82 | 0.0810613 | 1050.22ms | 9378 | 320 | 2283.69 | 3295.57 | 0.0830919 | 1.92055 | 8.76701 | 1.54585 | 0.000533829 | 2.96572e-05 | 7.33099e-06 | 1(Win) | true |
| simdjson (ondemand) | 2270.15 | 0.031447 | 1117.01ms | 9378 | 2560 | 3929.25 | 3939.63 | 0.0264866 | 2.2727 | 9.69482 | 1.7026 | 0.00126793 | 2.22429e-05 | 8.16405e-06 | 2(Loss) | true |
