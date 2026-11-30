
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 17644.8 | 0.0620674 | 1008.83ms | 53331 | 640 | 2048.48 | 2882.45 | 0.0190304 | 0.295991 | 1.538 | 0.0984231 | 3.8029e-05 | 2.02157e-06 | 1.46491e-07 | 1(Win) | true |
| simdjson (stage-1) | 15349.2 | 0.0339221 | 1058.41ms | 53331 | 4890 | 6178.21 | 3313.56 | 0.0289301 | 0.337893 | 1.56376 | 0.066303 | 3.35943e-05 | 2.7877e-06 | 4.4097e-07 | 2(Loss) | true |
