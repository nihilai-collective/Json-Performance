
----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14492.8 | 2.11274 | 34.4581ms | 4857 | 4890 | 222963 | 319.607 | 0.526809 | 1(Win) | true |
| simdjson (reflection) | 10133.8 | 1.57774 | 48.756ms | 4857 | 4890 | 254315 | 457.083 | 0.435734 | 2(Loss) | true |
| Glaze | 2851.16 | 0.877751 | 164.095ms | 4857 | 1280 | 260283 | 1624.6 | 0.0615157 | 3(Loss) | true |
