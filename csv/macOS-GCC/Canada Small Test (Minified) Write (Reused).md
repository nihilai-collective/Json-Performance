
----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) STATISTICAL TIE | 2046.68 | 0.371309 | 220.259ms | 4630 | 2560 | 164275 | 2157.4 | 0.0648508 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 2041.57 | 0.700487 | 221.201ms | 4630 | 640 | 146897 | 2162.8 | 0.276651 | 1(Tie) | true |
| Glaze | 2013.46 | 0.520307 | 225.755ms | 4630 | 1280 | 166651 | 2193 | 0.173579 | 3(Loss) | true |
