
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 4913.7 | 0.296141 | 79.4588ms | 3808 | 80 | 383.235 | 739.075 | 0.0710852 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 4891.98 | 0.132863 | 79.7475ms | 3808 | 4890 | 4757.09 | 742.356 | 0.224972 | 1(Tie) | true |
| simdjson (ondemand) | 4507.18 | 0.0974432 | 86.0865ms | 3808 | 640 | 394.518 | 805.734 | 0.000387846 | 3(Loss) | true |
| Glaze | 2700.49 | 0.15571 | 141.353ms | 3808 | 80 | 350.777 | 1344.79 | 0.391645 | 4(Loss) | true |
