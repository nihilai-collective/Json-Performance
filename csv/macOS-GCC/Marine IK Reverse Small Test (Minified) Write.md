
----
### Marine IK Reverse Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3081.18 | 0.683562 | 164.77ms | 4918 | 2560 | 277166 | 1522.2 | 0.0262709 | 1(Win) | true |
| simdjson (reflection) | 2083.59 | 0.638491 | 229.592ms | 4918 | 1280 | 264406 | 2251 | 0.714538 | 2(Loss) | true |
| Glaze | 1078.75 | 0.116735 | 412.519ms | 4604 | 4890 | 110392 | 4070.19 | 0.399105 | 3(Loss) | true |
