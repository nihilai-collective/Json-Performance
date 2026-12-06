
----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2372.4 | 1.36111 | 63.7601ms | 1313 | 4890 | 252377 | 527.81 | 0.992267 | 1(Win) | true |
| simdjson (reflection) DID NOT CONVERGE | 2074.28 | 1.2862 | 69.6079ms | 1313 | 4890 | 294798 | 603.668 | 7.91346 | -(Loss) | false |
| Glaze | 1125.65 | 1.15307 | 141.744ms | 1313 | 640 | 105297 | 1112.4 | 0.251076 | 3(Loss) | true |
