
----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 4392.5 | 0.0753705 | 99.1941ms | 4215 | 160 | 76.1193 | 915.138 | 0.290096 | 0.547797 | 1(Win) | true |
| simdjson (reflection) | 4172.34 | 0.206622 | 103.374ms | 4215 | 40 | 158.507 | 963.425 | 0.00432466 | 0.577954 | 2(Loss) | true |
| Glaze | 2925.57 | 0.12288 | 153.297ms | 4215 | 30 | 85.5172 | 1374 | 0.289531 | 0.831056 | 3(Loss) | true |
