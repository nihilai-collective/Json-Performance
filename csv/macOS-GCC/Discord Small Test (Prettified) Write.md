
----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12385.1 | 1.2551 | 62.518ms | 7376 | 4890 | 248489 | 567.964 | 1.85868 | 1(Win) | true |
| Glaze | 2159.09 | 0.441748 | 327.947ms | 7376 | 1280 | 265131 | 3258 | 0.984683 | 2(Loss) | true |
| simdjson (reflection) | 291.485 | 0.273001 | 2277.05ms | 7376 | 2560 | 1.11116e+07 | 24132.6 | 0.10266 | 3(Loss) | true |
