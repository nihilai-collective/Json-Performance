
----
### Random Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 847.851 | 0.0256636 | 1278.98ms | 4926 | 4890 | 9887.66 | 5540.83 | 0.0948894 | 6.07871 | 26.5861 | 5.2767 | 0.00969307 | 0.000149451 | 8.02885e-05 | 1(Win) | true |
| simdjson (ondemand) | 474.59 | 0.12449 | 1722.1ms | 4926 | 160 | 24296.5 | 9898.65 | 0.0669731 | 10.8897 | 45.4137 | 9.0674 | 0.0247386 | 0.000144641 | 7.86642e-05 | 2(Loss) | true |
