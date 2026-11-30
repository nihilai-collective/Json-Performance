
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1177.6 | 0.104492 | 358.7ms | 4390 | 2560 | 35330.2 | 3555.23 | 0 | 2.56398 | 1(Win) | true |
| Jsonifier (two-stage) | 970.8 | 0.066612 | 433.396ms | 4390 | 4890 | 40353.7 | 4312.56 | 0.296561 | 3.11636 | 2(Loss) | true |
| Glaze | 902.418 | 0.0791976 | 466.259ms | 4390 | 4890 | 66015.5 | 4639.35 | 0.164549 | 3.34793 | 3(Loss) | true |
| simdjson (ondemand) | 615.457 | 0.0564752 | 680.801ms | 4390 | 4890 | 72170.2 | 6802.47 | 0.169489 | 4.92054 | 4(Loss) | true |
