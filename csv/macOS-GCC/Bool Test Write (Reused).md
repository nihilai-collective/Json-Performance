
----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3715.35 | 3.60878 | 33.7341ms | 905 | 2560 | 179912 | 232.3 | 1.17596 | 1(Win) | true |
| simdjson (reflection) | 2415.9 | 2.08487 | 47.9439ms | 905 | 4890 | 271274 | 357.248 | 1.28537 | 2(Loss) | true |
| Glaze | 821.194 | 0.837357 | 120.284ms | 905 | 1280 | 99137.3 | 1051 | 1.92236 | 3(Loss) | true |
