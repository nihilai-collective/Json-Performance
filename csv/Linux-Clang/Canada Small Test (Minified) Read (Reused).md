
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1014.82 | 0.231956 | 522.524ms | 4630 | 2560 | 260755 | 4351.02 | 0.220286 | 2.42359 | 1(Win) | true |
| Jsonifier (two-stage) | 886.657 | 0.393544 | 589.374ms | 4630 | 640 | 245821 | 4979.96 | 0.0712738 | 2.77681 | 2(Loss) | true |
| Glaze | 847.041 | 0.128987 | 612.872ms | 4630 | 30 | 1356.33 | 5212.87 | 0.0185473 | 2.9068 | 3(Loss) | true |
| simdjson (ondemand) | 777.764 | 0.305699 | 671.043ms | 4630 | 640 | 192767 | 5677.19 | 0.330194 | 3.16687 | 4(Loss) | true |
