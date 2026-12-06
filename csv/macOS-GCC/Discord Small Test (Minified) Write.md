
----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11520.6 | 1.78333 | 43.6449ms | 4857 | 4890 | 251395 | 402.061 | 4.32313 | 1(Win) | true |
| simdjson (reflection) | 9315.47 | 1.45848 | 52.107ms | 4857 | 4890 | 257181 | 497.237 | 0.869855 | 2(Loss) | true |
| Glaze | 2729.2 | 0.572368 | 171.327ms | 4857 | 2560 | 241578 | 1697.2 | 0.469153 | 3(Loss) | true |
