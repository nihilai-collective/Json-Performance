
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2186.6 | 0.24355 | 246.309ms | 4215 | 4890 | 98026.4 | 1838.35 | 0.470648 | 1.11537 | 1(Win) | true |
| Glaze | 1198.03 | 0.324214 | 381.552ms | 4215 | 1280 | 151474 | 3355.3 | 0.117562 | 2.04942 | 2(Loss) | true |
| simdjson (ondemand) | 906.847 | 0.221956 | 479.762ms | 4215 | 2560 | 247800 | 4432.65 | 0.248209 | 2.7132 | 3(Loss) | true |
