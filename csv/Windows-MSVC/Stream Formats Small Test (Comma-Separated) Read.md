
----
### Stream Formats Small Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3469.37 | 0.60094 | 6715.72ms | 16002591 | 30 | 2.09635e+10 | 4.39886e+06 | 0.0523346 | 0.713617 | 1(Win) | true |
| simdjson (ondemand) DID NOT CONVERGE | 2106.96 | 0.1555 | 5224.2ms | 16002591 | 30 | 3.80582e+09 | 7.24326e+06 | 4.64087 | 1.17506 | -(Loss) | false |
