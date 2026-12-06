
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1730.78 | 1.02557 | 75.1411ms | 1213 | 4890 | 229764 | 668.375 | 1.75296 | 1(Win) | true |
| Glaze | 808.843 | 1.02748 | 134.074ms | 1213 | 1280 | 276408 | 1430.2 | 2.09474 | 2(Loss) | true |
| simdjson (reflection) | 759.445 | 0.524581 | 159.902ms | 1213 | 4890 | 312222 | 1523.23 | 1.50494 | 3(Loss) | true |
| simdjson (ondemand) | 276.788 | 0.453985 | 429.133ms | 1213 | 1280 | 460809 | 4179.4 | 0.582403 | 4(Loss) | true |
