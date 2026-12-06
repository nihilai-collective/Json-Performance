
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2616.26 | 0.0486815 | 346.505ms | 9378 | 160 | 443.104 | 3418.45 | 0.00438815 | 1(Win) | true |
| Jsonifier (two-stage) | 2356.46 | 0.0523238 | 385.322ms | 9378 | 80 | 315.492 | 3795.34 | 0.0682223 | 2(Loss) | true |
| Glaze | 1672.47 | 0.0703489 | 541.269ms | 9378 | 320 | 4528.65 | 5347.52 | 0.0808717 | 3(Loss) | true |
| simdjson (ondemand) | 1620.2 | 0.0759251 | 560.087ms | 9378 | 4890 | 85893.8 | 5520.02 | 0.0683436 | 4(Loss) | true |
