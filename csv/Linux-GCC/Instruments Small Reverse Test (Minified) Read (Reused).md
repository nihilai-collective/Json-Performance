
----
### Instruments Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 641.012 | 0.0294513 | 1422.68ms | 4669 | 1280 | 5357.15 | 6946.37 | 0.396717 | 8.08061 | 36.2821 | 7.12572 | 0.00942737 | 3.64773e-05 | 6.1911e-06 | 1(Win) | true |
| simdjson (ondemand) | 240.069 | 0.0285818 | 2576.7ms | 4669 | 2560 | 71943.8 | 18547.6 | 0.00110357 | 21.2915 | 93.8606 | 19.1054 | 0.0562745 | 0.000109265 | 5.89828e-05 | 2(Loss) | true |
