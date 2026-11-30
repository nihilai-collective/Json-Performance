
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1653.84 | 0.0425795 | 6997ms | 108313 | 640 | 452644 | 62458 | 0.0424255 | 3.06235 | 13.0648 | 2.64082 | 0.00387191 | 3.00056e-05 | 2.21724e-05 | 1(Win) | true |
| simdjson (ondemand) | 1493.21 | 0.155511 | 7649.2ms | 108313 | 160 | 1.85164e+06 | 69176.5 | 0.00144556 | 3.38586 | 15.1347 | 2.45097 | 0.00788254 | 7.96303e-06 | 4.21233e-06 | 2(Loss) | true |
