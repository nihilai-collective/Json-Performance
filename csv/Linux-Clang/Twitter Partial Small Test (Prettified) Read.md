
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 6630.75 | 0.406685 | 784.289ms | 3808 | 1280 | 6350.31 | 547.69 | 0.314112 | 0.82245 | 3.21586 | 0.412553 | 0.000270196 | 3.13895e-05 | 3.0774e-06 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 6612.13 | 0.18546 | 785.484ms | 3808 | 4890 | 5073.67 | 549.232 | 0.165609 | 0.82082 | 3.21586 | 0.412553 | 0.000265773 | 4.47879e-05 | 1.17608e-05 | 1(Tie) | true |
| simdjson (ondemand) | 6415.16 | 0.138469 | 785.701ms | 3808 | 4890 | 3004.66 | 566.096 | 0.0588588 | 0.845737 | 3.19695 | 0.346113 | 0.000536971 | 3.7538e-05 | 4.72582e-06 | 3(Loss) | true |
| Glaze | 3375.13 | 0.183717 | 839.344ms | 3808 | 2560 | 10003.5 | 1075.99 | 0.0697884 | 1.55982 | 6.48057 | 1.20746 | 0.000379341 | 2.71837e-05 | 5.129e-06 | 4(Loss) | true |
