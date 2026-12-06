
----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16127 | 2.32385 | 30.0439ms | 4669 | 4890 | 201311 | 276.103 | 3.86383 | 1(Win) | true |
| simdjson (reflection) | 9708.21 | 1.57494 | 49.462ms | 4669 | 4890 | 255155 | 458.654 | 0.493773 | 2(Loss) | true |
| Glaze | 2276.67 | 0.321386 | 200.266ms | 4669 | 1280 | 50572.3 | 1955.8 | 0.0102249 | 3(Loss) | true |
