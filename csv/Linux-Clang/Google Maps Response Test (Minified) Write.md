
----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12292.6 | 0.143509 | 825.234ms | 11812 | 4890 | 8457.16 | 916.389 | 0.0643564 | 0.429583 | 2.09694 | 0.278869 | 0.000115182 | 3.26866e-05 | 1.11495e-05 | 1(Win) | true |
| Glaze | 3883.57 | 0.166157 | 1032ms | 11812 | 1280 | 29732.6 | 2900.63 | 0.0656483 | 1.32073 | 5.63495 | 0.82213 | 0.000397702 | 2.29507e-05 | 8.33369e-06 | 2(Loss) | true |
