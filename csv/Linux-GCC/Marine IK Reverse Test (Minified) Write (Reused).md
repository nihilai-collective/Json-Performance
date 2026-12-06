
----
### Marine IK Reverse Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1448.09 | 0.0688466 | 7944.66ms | 1922245 | 320 | 2.43075e+08 | 1.26594e+06 | 0.0834474 | 1.70966 | 1(Win) | true |
| simdjson (reflection) | 1097.2 | 0.0331093 | 5235.5ms | 1922245 | 160 | 4.89627e+07 | 1.67079e+06 | 0.015971 | 2.25642 | 2(Loss) | true |
| Glaze | 957.249 | 0.0540737 | 5688.33ms | 1833577 | 80 | 7.80567e+07 | 1.82673e+06 | 0.0118053 | 2.58633 | 3(Loss) | true |
