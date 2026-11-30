
----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 5595.4 | 5.01068 | 92.4669ms | 4215 | 160 | 207322 | 718.4 | 2.04545 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5581.42 | 1.79103 | 80.6328ms | 4215 | 1280 | 212973 | 720.2 | 2.70964 | 1(Tie) | true |
| Glaze | 2483.53 | 0.456398 | 186.309ms | 4215 | 4890 | 266841 | 1618.56 | 0.970598 | 3(Loss) | true |
