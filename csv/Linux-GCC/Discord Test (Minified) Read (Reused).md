
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3905.69 | 0.185477 | 2473.93ms | 56369 | 1280 | 834205 | 13763.9 | 0.116836 | 1.29792 | 6.59196 | 1.26875 | 0.00131328 | 3.13642e-05 | 1.16282e-05 | 1(Win) | true |
| Glaze | 2910.13 | 0.0687886 | 2934.52ms | 56369 | 2560 | 413359 | 18472.6 | 0.442341 | 1.73268 | 8.96184 | 1.75726 | 0.00208114 | 1.37695e-05 | 5.68242e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2393.93 | 0.0312174 | 3343.26ms | 56369 | 2560 | 125803 | 22455.8 | 0.118778 | 2.10198 | 10.5828 | 1.75102 | 0.00251855 | 2.04429e-05 | 1.04986e-05 | 3(Loss) | true |
| simdjson (reflection) | 1820.88 | 0.0386576 | 4075.56ms | 56369 | 2560 | 333449 | 29522.9 | 0.00690057 | 2.74311 | 12.0995 | 1.9724 | 0.00317591 | 4.31033e-05 | 2.88279e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1637.92 | 0.0228223 | 4419.77ms | 56369 | 4890 | 274361 | 32820.7 | 0.13582 | 3.05763 | 12.7229 | 2.23012 | 0.00835163 | 2.10525e-05 | 1.03358e-05 | 5(Loss) | true |
