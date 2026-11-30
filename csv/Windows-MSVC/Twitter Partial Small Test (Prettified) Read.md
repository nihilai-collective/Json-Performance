
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5882.83 | 0.134506 | 64.0628ms | 3808 | 4890 | 3371.43 | 617.321 | 0.0542675 | 0.502314 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5859.62 | 0.216549 | 64.2582ms | 3808 | 2560 | 4611.12 | 619.766 | 0.0504477 | 0.503335 | 1(Tie) | true |
| simdjson (ondemand) | 4939.37 | 0.292295 | 76.0008ms | 3808 | 1280 | 5911.59 | 735.234 | 0.010627 | 0.599965 | 3(Loss) | true |
| Glaze | 3527.42 | 0.183013 | 107.136ms | 3808 | 640 | 2272.08 | 1029.53 | 0.438199 | 0.849684 | 4(Loss) | true |
