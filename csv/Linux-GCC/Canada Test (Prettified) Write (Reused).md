
----
### Canada Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4926.22 | 0.0755313 | 8200.75ms | 6661989 | 320 | 3.03658e+08 | 1.2897e+06 | 0.272719 | 1.0156 | 3.18681 | 0.28277 | 0.0016255 | 0.0284199 | 0.000119419 | 1(Win) | true |
| Glaze | 3922.89 | 0.151328 | 5065.22ms | 6661897 | 40 | 2.40262e+08 | 1.61954e+06 | 0.0464298 | 1.28007 | 4.33307 | 0.464028 | 0.00372574 | 0.0248237 | 4.5415e-05 | 2(Loss) | true |
| simdjson (reflection) | 433.077 | 0.596921 | 10203.2ms | 6661989 | 30 | 2.30056e+11 | 1.46703e+07 | 1.0565 | 11.4425 | 36.341 | 4.85391 | 0.0135458 | 0.254433 | 0.101313 | 3(Loss) | true |
