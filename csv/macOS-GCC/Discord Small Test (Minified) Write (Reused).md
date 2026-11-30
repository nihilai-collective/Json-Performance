
----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11289.8 | 1.76212 | 44.1751ms | 4857 | 4890 | 255589 | 410.281 | 0.239573 | 1(Win) | true |
| simdjson (reflection) | 8819.49 | 2.67501 | 56.4101ms | 4857 | 1280 | 252644 | 525.2 | 0.45489 | 2(Loss) | true |
| Glaze | 2739.01 | 0.446959 | 181.533ms | 4857 | 4890 | 279378 | 1691.12 | 0.56602 | 3(Loss) | true |
