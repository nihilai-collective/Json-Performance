
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1781.85 | 0.0309446 | 6693.51ms | 108313 | 1280 | 411906 | 57970.8 | 0.10569 | 2.83777 | 12.3772 | 2.47931 | 0.00369337 | 2.39829e-05 | 1.75418e-05 | 1(Win) | true |
| simdjson (ondemand) | 1627.13 | 0.0424326 | 7271.91ms | 108313 | 2560 | 1.85761e+06 | 63483 | 0.0583672 | 3.10372 | 14.4448 | 2.28876 | 0.00602098 | 8.20106e-06 | 4.07889e-06 | 2(Loss) | true |
