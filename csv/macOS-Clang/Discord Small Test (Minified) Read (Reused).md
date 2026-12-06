
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2680.84 | 0.0724846 | 189.015ms | 4857 | 320 | 501.921 | 1727.81 | 0.0123003 | 1(Win) | true |
| Jsonifier (two-stage) | 1947.73 | 0.0948774 | 252.497ms | 4857 | 4890 | 24894.9 | 2378.14 | 0.0341015 | 2(Loss) | true |
| Glaze | 1860.58 | 0.440172 | 266.723ms | 4857 | 40 | 4803.38 | 2489.55 | 0.0274405 | 3(Loss) | true |
| simdjson (ondemand) | 726.013 | 0.101557 | 681.636ms | 4857 | 4890 | 205295 | 6380.05 | 0.48531 | 4(Loss) | true |
