
----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 2512.43 | 1.60228 | 56.0819ms | 1213 | 4890 | 266147 | 460.434 | 2.18232 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2458.21 | 1.76845 | 58.677ms | 1213 | 4890 | 338673 | 470.59 | 0.277649 | 1(Tie) | true |
| Glaze | 1026.27 | 1.70452 | 134.067ms | 1213 | 320 | 118129 | 1127.2 | 0.0710227 | 3(Loss) | true |
