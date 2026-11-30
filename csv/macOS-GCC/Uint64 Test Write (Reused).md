
----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 2749.07 | 4.66704 | 57.194ms | 1213 | 640 | 246839 | 420.8 | 0.567108 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2567.83 | 2.1933 | 58.5091ms | 1213 | 2560 | 249935 | 450.5 | 1.55546 | 1(Tie) | true |
| Glaze | 980.179 | 0.685618 | 146.856ms | 1213 | 2560 | 167616 | 1180.2 | 0.889041 | 3(Loss) | true |
