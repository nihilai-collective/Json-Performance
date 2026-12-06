
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2427.47 | 0.0194171 | 7969.54ms | 183677 | 4890 | 960016 | 72160.7 | 0.21361 | 2.0996 | 9.33428 | 1.67447 | 0.00232537 | 1.52063e-05 | 1.01617e-05 | 1(Win) | true |
| simdjson (ondemand) | 2343.37 | 0.032449 | 8217.81ms | 183677 | 2560 | 1.50616e+06 | 74750.5 | 0.0426059 | 2.16117 | 10.2048 | 1.46289 | 0.00360936 | 1.30026e-05 | 8.1176e-06 | 2(Loss) | true |
