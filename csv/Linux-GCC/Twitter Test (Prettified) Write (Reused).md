
----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 19013.3 | 0.0444151 | 4363.78ms | 716365 | 1280 | 326007 | 35931.7 | 0.162624 | 0.266203 | 0.724758 | 0.0964202 | 0.000175454 | 0.00496153 | 1.00289e-05 | 1(Win) | true |
| Glaze | 6546.91 | 0.129834 | 5720.61ms | 716365 | 1280 | 2.34956e+07 | 104351 | 0.0878087 | 0.775884 | 2.69622 | 0.435824 | 0.000343621 | 0.00404096 | 4.32173e-05 | 2(Loss) | true |
| simdjson (reflection) | 519.455 | 0.236433 | 8324.92ms | 716365 | 320 | 3.09414e+09 | 1.31518e+06 | 0.385622 | 9.76308 | 30.5421 | 6.83051 | 0.0695981 | 0.292624 | 0.000789446 | 3(Loss) | true |
