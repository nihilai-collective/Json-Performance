
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3644.99 | 0.0882848 | 791.912ms | 2632 | 640 | 236.554 | 688.636 | 0.306955 | 1.51621 | 6.13032 | 1.01938 | 0.00110835 | 3.50256e-05 | 1.06858e-05 | 1(Win) | true |
| Glaze | 2584.12 | 0.0498443 | 819.108ms | 2632 | 640 | 150.023 | 971.345 | 0.00402132 | 2.07527 | 9.23366 | 1.68351 | 0.00096647 | 1.42477e-05 | 5.93655e-07 | 2(Loss) | true |
| Jsonifier (two-stage) | 2336.72 | 0.0914228 | 831.956ms | 2632 | 320 | 308.615 | 1074.18 | 0.117961 | 2.28649 | 9.40426 | 1.41375 | 0.000759878 | 1.8997e-05 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 1997.9 | 0.127712 | 856.712ms | 2632 | 4890 | 12589 | 1256.35 | 0.0346579 | 2.64497 | 9.00874 | 1.61512 | 0.0014022 | 0.000110952 | 6.45664e-05 | 4(Loss) | true |
| simdjson (reflection) | 1950.72 | 0.1098 | 858.884ms | 2632 | 80 | 159.69 | 1286.74 | 0.131318 | 2.72463 | 8.92249 | 1.38982 | 0.00190445 | 0.000113982 | 2.37462e-05 | 5(Loss) | true |
