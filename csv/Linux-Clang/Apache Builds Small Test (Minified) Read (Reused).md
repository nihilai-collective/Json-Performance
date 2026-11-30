
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3621.13 | 0.316964 | 806.829ms | 2632 | 640 | 3089.47 | 693.173 | 0.133849 | 1.47471 | 5.74772 | 1.08055 | 0.000797279 | 6.8864e-05 | 1.12794e-05 | 1(Win) | true |
| Glaze | 2517.54 | 0.156965 | 840.972ms | 2632 | 2560 | 6269.96 | 997.033 | 0.0354834 | 2.08408 | 9.47948 | 1.69947 | 0.00145193 | 3.93296e-05 | 7.12386e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 2392.85 | 0.299058 | 850.204ms | 2632 | 1280 | 12596.8 | 1048.99 | 0.149549 | 2.18323 | 9.31307 | 1.42211 | 0.000780953 | 5.55067e-05 | 9.49848e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1654.43 | 0.0940584 | 901.949ms | 2632 | 4890 | 9958.18 | 1517.18 | 0.27592 | 3.12844 | 11.2223 | 1.82257 | 0.00176101 | 9.25373e-05 | 2.73494e-05 | 4(Loss) | true |
