
----
### Random Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 833.707 | 0.0292875 | 1306.64ms | 5094 | 4890 | 14241.8 | 5827 | 0.659827 | 6.19465 | 27.0194 | 5.17315 | 0.00642943 | 5.12653e-05 | 1.54157e-05 | 1(Win) | true |
| simdjson (ondemand) | 498.454 | 0.0334091 | 1706.6ms | 5094 | 4890 | 51844.8 | 9746.16 | 0.0512207 | 10.3291 | 42.1292 | 8.2768 | 0.0235699 | 0.000187999 | 0.00011349 | 2(Loss) | true |
