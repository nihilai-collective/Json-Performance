
----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 17041.2 | 0.0701889 | 1352.52ms | 108313 | 2560 | 46338 | 6061.5 | 0.12129 | 0.298537 | 1.40901 | 0.193273 | 0.000166315 | 5.16443e-06 | 2.41632e-06 | 1(Win) | true |
| Glaze | 4617.23 | 0.0844743 | 2988.53ms | 108313 | 4890 | 1.74645e+06 | 22371.7 | 0.0016928 | 1.09145 | 3.26324 | 0.411419 | 0.000272077 | 2.76843e-05 | 1.38204e-05 | 2(Loss) | true |
