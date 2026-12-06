
----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 5361.08 | 1.15408 | 87.0228ms | 4215 | 2560 | 191692 | 749.8 | 0.347966 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5190.78 | 3.05501 | 96.6331ms | 4215 | 320 | 179104 | 774.4 | 0.623701 | 1(Tie) | true |
| Glaze | 2576.75 | 0.925995 | 180.9ms | 4215 | 1280 | 267101 | 1560 | 1.46539 | 3(Loss) | true |
