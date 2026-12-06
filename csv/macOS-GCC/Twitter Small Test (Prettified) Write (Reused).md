
----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18003.1 | 2.6438 | 25.492ms | 4300 | 4890 | 177340 | 227.782 | 0.618493 | 1(Win) | true |
| Glaze | 3974.41 | 0.50559 | 106.389ms | 4300 | 1280 | 34833.6 | 1031.8 | 1.1307 | 2(Loss) | true |
| simdjson (reflection) | 422.354 | 0.198747 | 979.67ms | 4300 | 1280 | 476647 | 9709.4 | 0.0144169 | 3(Loss) | true |
