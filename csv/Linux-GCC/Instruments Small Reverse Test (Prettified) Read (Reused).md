
----
### Instruments Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 965.143 | 0.0195653 | 1509.83ms | 7932 | 4890 | 11499.1 | 7837.74 | 0.0207892 | 5.33967 | 22.9658 | 4.49067 | 0.00505485 | 2.89784e-05 | 4.4602e-06 | 1(Win) | true |
| simdjson (ondemand) | 410.414 | 0.020327 | 2572.11ms | 7932 | 4890 | 68640.1 | 18431.5 | 0.125565 | 12.3929 | 55.1244 | 11.0959 | 0.0347777 | 4.8856e-05 | 1.6526e-05 | 2(Loss) | true |
