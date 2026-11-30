
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2262.22 | 0.0410637 | 6698.14ms | 264040 | 1280 | 2.67421e+06 | 111310 | 0.0418713 | 2.23161 | 8.97711 | 1.54936 | 0.00398359 | 1.9478e-05 | 8.00068e-06 | 1(Win) | true |
| simdjson (ondemand) | 1866.95 | 0.0938838 | 8052.02ms | 264040 | 640 | 1.02621e+07 | 134877 | 0.0865527 | 2.69586 | 9.81682 | 1.50868 | 0.0106854 | 1.76465e-05 | 5.88216e-06 | 2(Loss) | true |
