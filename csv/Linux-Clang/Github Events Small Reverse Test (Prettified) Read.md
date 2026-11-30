
----
### Github Events Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1096.24 | 0.103884 | 914.216ms | 2158 | 80 | 304.281 | 1877.35 | 0.0532382 | 4.80072 | 16.8624 | 3.46803 | 0.00172034 | 6.37164e-05 | 2.31696e-05 | 1(Win) | true |
| simdjson (ondemand) | 879.316 | 0.0552555 | 956.513ms | 2158 | 4890 | 8178.47 | 2340.49 | 0.523624 | 5.93616 | 23.7525 | 4.22058 | 0.00261717 | 0.000121865 | 6.11223e-05 | 2(Loss) | true |
