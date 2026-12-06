
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2484.34 | 0.162065 | 853.945ms | 18245 | 2560 | 329826 | 7003.8 | 0.249055 | 1(Win) | true |
| Jsonifier | 2390.61 | 0.414616 | 869.581ms | 18245 | 320 | 291417 | 7278.4 | 0.198238 | 2(Loss) | true |
| simdjson (reflection) | 2112.6 | 0.207454 | 957.767ms | 18245 | 1280 | 373686 | 8236.2 | 0.00728438 | 3(Loss) | true |
| simdjson (ondemand) | 1529.35 | 0.093841 | 1278.46ms | 18245 | 4890 | 557401 | 11377.2 | 0.258522 | 4(Loss) | true |
| Glaze | 1493.45 | 0.0956618 | 1312.06ms | 18245 | 4890 | 607424 | 11650.7 | 0.0259475 | 5(Loss) | true |
