
----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16921.4 | 0.105467 | 2703.02ms | 475954 | 1280 | 1.02447e+06 | 26824.4 | 0.108975 | 1(Win) | true |
| simdjson (reflection) | 12333 | 0.0719516 | 3875.61ms | 475954 | 2560 | 1.79519e+06 | 36804 | 0.0244598 | 2(Loss) | true |
| Glaze | 4510.85 | 0.0585518 | 5184.43ms | 475954 | 2560 | 8.88656e+06 | 100625 | 0.0872312 | 3(Loss) | true |
