
----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1800.77 | 0.0462909 | 6490.01ms | 1922245 | 80 | 1.77657e+07 | 1.01801e+06 | 0.0313972 | 2.80252 | 11.1514 | 1.56309 | 0.00538305 | 0.0599537 | 0.000266368 | 1(Win) | true |
| simdjson (reflection) | 1328.11 | 0.043609 | 8762.41ms | 1922245 | 320 | 1.15944e+08 | 1.3803e+06 | 0.110525 | 3.79482 | 13.6342 | 1.13437 | 0.0101683 | 0.0522085 | 9.83063e-05 | 2(Loss) | true |
| Glaze | 1004.23 | 0.258723 | 5419.5ms | 1833577 | 160 | 3.2473e+09 | 1.74127e+06 | 0.423149 | 5.02559 | 16.0427 | 1.0527 | 0.000987482 | 0.0495945 | 0.000110225 | 3(Loss) | true |
