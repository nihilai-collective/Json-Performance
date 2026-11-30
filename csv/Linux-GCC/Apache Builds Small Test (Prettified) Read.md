
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3027.33 | 0.107936 | 825.111ms | 3370 | 2560 | 3361.37 | 1061.62 | 0.109456 | 1.75748 | 6.85816 | 1.24985 | 0.000596601 | 3.91784e-05 | 1.26345e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2393.76 | 0.10294 | 854.365ms | 3370 | 160 | 305.624 | 1342.61 | 0.112315 | 2.21591 | 8.73531 | 1.38724 | 0.00110905 | 2.04006e-05 | 1.8546e-06 | 2(Loss) | true |
| simdjson (reflection) | 2250.48 | 0.105266 | 863.677ms | 3370 | 80 | 180.79 | 1428.09 | 0.0148823 | 2.35301 | 7.73591 | 1.23472 | 0.00166172 | 6.30564e-05 | 1.8546e-05 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 2119.59 | 0.197359 | 894.094ms | 3370 | 40 | 358.204 | 1516.28 | 0.00274804 | 2.49313 | 8.53234 | 1.56083 | 0.0015727 | 0 | 0 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 2113.79 | 0.0862681 | 884.073ms | 3370 | 1280 | 2202.14 | 1520.43 | 0.0981357 | 2.49921 | 10.6374 | 2.05668 | 0.0009477 | 2.85145e-05 | 1.3214e-05 | 4(Tie) | true |
