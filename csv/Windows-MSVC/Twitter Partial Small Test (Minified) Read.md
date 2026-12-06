
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 5078.65 | 0.722653 | 59.4128ms | 2889 | 160 | 2459.12 | 542.5 | 0.229885 | 0.460614 | 1(Win) | true |
| Jsonifier | 4956.59 | 0.249785 | 60.8476ms | 2889 | 1280 | 2467.6 | 555.859 | 0.238362 | 0.470387 | 2(Loss) | true |
| simdjson (ondemand) | 2910.39 | 0.633704 | 98.5202ms | 2889 | 4890 | 175985 | 946.667 | 0.0632302 | 0.822894 | 3(Loss) | true |
| Glaze | 2548.13 | 0.286278 | 114.309ms | 2889 | 160 | 1533.02 | 1081.25 | 0.345622 | 0.944514 | 4(Loss) | true |
