
----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11282.9 | 1.23176 | 115.195ms | 11812 | 40 | 6049.48 | 998.4 | 0 | 1(Win) | true |
| simdjson (reflection) | 8309.83 | 1.03845 | 132.969ms | 11812 | 1280 | 253657 | 1355.6 | 0.803093 | 2(Loss) | true |
| Glaze | 2015.39 | 0.216583 | 562.941ms | 11812 | 2560 | 375164 | 5589.4 | 0.204374 | 3(Loss) | true |
