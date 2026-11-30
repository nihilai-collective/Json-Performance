
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1816.97 | 0.162975 | 66.4208ms | 1213 | 30 | 32.2989 | 636.667 | 0.0366627 | 1.30525 | 1(Win) | true |
| simdjson (reflection) | 1164.39 | 0.0684647 | 102.44ms | 1213 | 80 | 37.0125 | 993.487 | 0.0969749 | 2.07125 | 2(Loss) | true |
| Glaze | 994.718 | 0.180264 | 123.206ms | 1213 | 40 | 175.792 | 1162.95 | 0.159332 | 2.41719 | 3(Loss) | true |
| simdjson (ondemand) | 332.607 | 0.0255306 | 358.703ms | 1213 | 40 | 31.5385 | 3478 | 0.183391 | 7.38992 | 4(Loss) | true |
