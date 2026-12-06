
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1974.55 | 0.0986528 | 9496.79ms | 5373214 | 80 | 5.24375e+08 | 2.59518e+06 | 0.00809596 | 1.25388 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1918.71 | 0.07726 | 9890.15ms | 5373214 | 40 | 1.70302e+08 | 2.6707e+06 | 0.178658 | 1.29037 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1912.01 | 0.253564 | 9626.1ms | 5373214 | 40 | 1.84723e+09 | 2.68005e+06 | 0.868286 | 1.29489 | 2(Tie) | true |
| Glaze | 1741.07 | 0.0725266 | 5221.3ms | 5373214 | 40 | 1.8226e+08 | 2.94319e+06 | 0.184897 | 1.42202 | 4(Loss) | true |
