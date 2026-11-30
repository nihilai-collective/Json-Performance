
----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11590.8 | 0.166154 | 736.1ms | 2632 | 640 | 82.8605 | 216.558 | 0.434064 | 0.524724 | 1.73442 | 0.253419 | 0.000379939 | 3.08701e-05 | 5.3429e-06 | 1(Win) | true |
| simdjson (reflection) | 8251.88 | 0.134852 | 744.771ms | 2632 | 4890 | 822.787 | 304.182 | 0.726993 | 0.705927 | 2.51824 | 0.401216 | 0.000381027 | 2.96803e-05 | 1.34416e-05 | 2(Loss) | true |
| Glaze | 5258.72 | 0.151828 | 764.91ms | 2632 | 320 | 168.06 | 477.316 | 0.184311 | 1.05705 | 3.59005 | 0.569529 | 0.000379939 | 8.31117e-06 | 2.37462e-06 | 3(Loss) | true |
