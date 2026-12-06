
----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2574.47 | 0.653401 | 197.823ms | 4918 | 1280 | 181372 | 1821.8 | 0.0109794 | 1(Win) | true |
| simdjson (reflection) | 2135.39 | 0.522013 | 226.812ms | 4918 | 1280 | 168266 | 2196.4 | 0.344828 | 2(Loss) | true |
| Glaze | 1170.92 | 0.195686 | 385.225ms | 4604 | 4890 | 263295 | 3749.8 | 0.0987148 | 3(Loss) | true |
