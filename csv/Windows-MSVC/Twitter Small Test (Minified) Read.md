
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1400.95 | 0.402113 | 206.285ms | 2889 | 2560 | 160098 | 1966.64 | 0.294832 | 1.73804 | 1(Win) | true |
| Glaze | 1112.07 | 0.252936 | 261.567ms | 2889 | 160 | 6283.02 | 2477.5 | 0.10101 | 2.19406 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1080.66 | 0.710942 | 273.667ms | 2889 | 640 | 210266 | 2549.53 | 0.615178 | 2.25998 | 3(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1079.27 | 0.140728 | 264.981ms | 2889 | 320 | 4130 | 2552.81 | 0.0367377 | 2.26698 | 3(Tie) | true |
