
----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15909.8 | 0.097625 | 3610.93ms | 475954 | 160 | 124120 | 28529.9 | 0.235615 | 0.315718 | 1.0214 | 0.145107 | 0.00026808 | 0.00285986 | 1.12275e-05 | 1(Win) | true |
| simdjson (reflection) | 12705.5 | 0.0208545 | 4352.53ms | 475954 | 4890 | 271431 | 35725.2 | 0.0411857 | 0.39638 | 1.26996 | 0.180312 | 0.000272658 | 0.00431445 | 1.17362e-05 | 2(Loss) | true |
| Glaze | 9039.18 | 0.0942448 | 5809.74ms | 475954 | 4890 | 1.09521e+07 | 50215.3 | 0.108856 | 0.556567 | 2.21522 | 0.322105 | 0.000264864 | 0.00431428 | 1.51529e-05 | 3(Loss) | true |
