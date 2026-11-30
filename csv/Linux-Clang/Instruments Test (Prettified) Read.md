
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2388.33 | 0.0258412 | 8118.08ms | 183677 | 1280 | 459789 | 73343.4 | 0.0127988 | 2.11681 | 9.40924 | 1.70762 | 0.00235706 | 1.70859e-05 | 1.17351e-05 | 1(Win) | true |
| simdjson (ondemand) | 2326.79 | 0.0562646 | 8295.86ms | 183677 | 640 | 1.14828e+06 | 75283.2 | 0.177198 | 2.17237 | 10.1794 | 1.45872 | 0.0038069 | 1.34577e-05 | 8.88108e-06 | 2(Loss) | true |
