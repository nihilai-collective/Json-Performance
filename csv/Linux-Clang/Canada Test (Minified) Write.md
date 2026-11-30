
----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1450.7 | 0.0757982 | 8724.18ms | 2090326 | 320 | 3.47167e+08 | 1.37415e+06 | 0.378408 | 3.45452 | 10.7257 | 0.7755 | 0.0047702 | 0.0518801 | 0.000124574 | 1(Win) | true |
| Glaze | 950.463 | 0.0956748 | 6519.43ms | 2090234 | 160 | 6.44221e+08 | 2.0973e+06 | 0.256849 | 5.25832 | 9.34218 | 0.534094 | 0.000242736 | 0.0691683 | 0.00255589 | 2(Loss) | true |
