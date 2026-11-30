
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2056.14 | 0.184175 | 439.24ms | 9378 | 4890 | 313824 | 4349.69 | 0.0207917 | 1.47196 | 1(Win) | true |
| Jsonifier (two-stage) | 1928.72 | 0.165935 | 467.045ms | 9378 | 640 | 37891 | 4637.03 | 0.118076 | 1.56803 | 2(Loss) | true |
| Glaze | 1510.94 | 0.204449 | 600.61ms | 9378 | 640 | 93730.2 | 5919.22 | 0.448109 | 2.00368 | 3(Loss) | true |
| simdjson (ondemand) | 1244.08 | 0.0660202 | 722.018ms | 9378 | 4890 | 110151 | 7188.9 | 0.0237674 | 2.43489 | 4(Loss) | true |
