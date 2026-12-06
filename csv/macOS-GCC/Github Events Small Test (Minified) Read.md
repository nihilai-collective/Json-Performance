
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Glaze STATISTICAL TIE | 1463.4 | 1.13346 | 114.713ms | 1691 | 640 | 99851.2 | 1102 | 0.397686 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1451.87 | 0.521954 | 115.403ms | 1691 | 4890 | 164363 | 1110.75 | 0.121402 | 1(Tie) | true |
| Jsonifier (two-stage) | 1348.29 | 0.507617 | 123.038ms | 1691 | 4890 | 180261 | 1196.08 | 0.14067 | 3(Loss) | true |
| simdjson (ondemand) | 1215.36 | 0.740363 | 135.629ms | 1691 | 2560 | 247062 | 1326.9 | 0.477056 | 4(Loss) | true |
| simdjson (reflection) | 1167.45 | 0.519109 | 141.524ms | 1691 | 4890 | 251441 | 1381.35 | 0.41432 | 5(Loss) | true |
