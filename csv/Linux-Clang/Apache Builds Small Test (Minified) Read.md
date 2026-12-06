
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1831.57 | 0.0754128 | 855.687ms | 2632 | 2560 | 2734.35 | 1370.45 | 0.0960063 | 2.89604 | 11.3454 | 2.04597 | 0.00177607 | 6.63409e-05 | 1.32088e-05 | 1(Win) | true |
| simdjson (ondemand) | 1577.05 | 0.124802 | 874.329ms | 2632 | 160 | 631.318 | 1591.62 | 0.0494533 | 3.35325 | 12.3226 | 2.15426 | 0.0029469 | 5.69909e-05 | 2.37462e-06 | 2(Loss) | true |
