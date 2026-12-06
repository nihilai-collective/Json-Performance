
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2408.36 | 0.384242 | 310.678ms | 6701 | 2560 | 266127 | 2653.5 | 0.230415 | 1(Win) | true |
| Jsonifier | 2109.67 | 0.399574 | 338.001ms | 6701 | 4890 | 716394 | 3029.18 | 0.0322396 | 2(Loss) | true |
| Glaze | 2078.63 | 0.288353 | 350.529ms | 6701 | 4890 | 384309 | 3074.41 | 0.488487 | 3(Loss) | true |
| simdjson (reflection) | 1742.98 | 0.22327 | 411.84ms | 6701 | 4890 | 327690 | 3666.45 | 0.2244 | 4(Loss) | true |
| simdjson (ondemand) | 1629.18 | 0.140857 | 432.939ms | 6701 | 4890 | 149281 | 3922.56 | 0.316063 | 5(Loss) | true |
