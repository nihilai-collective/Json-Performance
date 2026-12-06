
----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3435.46 | 0.236578 | 42.9903ms | 1213 | 40 | 25.384 | 336.725 | 0.0321623 | 0.664901 | 1(Win) | true |
| simdjson (reflection) | 2338.28 | 0.114048 | 58.2403ms | 1213 | 80 | 25.4677 | 494.725 | 0.0101056 | 1.00435 | 2(Loss) | true |
| Glaze | 1396.92 | 0.0816865 | 92.3408ms | 1213 | 80 | 36.6074 | 828.112 | 0.0740181 | 1.71654 | 3(Loss) | true |
