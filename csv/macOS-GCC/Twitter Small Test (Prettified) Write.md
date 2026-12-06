
----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15572.9 | 2.40079 | 28.6021ms | 4300 | 4890 | 195442 | 263.329 | 0.89243 | 1(Win) | true |
| Glaze | 3206.51 | 0.719549 | 130.322ms | 4300 | 2560 | 216787 | 1278.9 | 0.0859375 | 2(Loss) | true |
| simdjson (reflection) | 421.621 | 0.0942247 | 979.771ms | 4300 | 4890 | 410706 | 9726.27 | 0.116031 | 3(Loss) | true |
