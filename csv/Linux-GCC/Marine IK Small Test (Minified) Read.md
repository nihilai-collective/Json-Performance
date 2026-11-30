
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 837.371 | 0.108493 | 1252.87ms | 4604 | 320 | 10355.9 | 5243.46 | 0.154359 | 6.1928 | 23.3864 | 5.01933 | 0.0066559 | 3.80104e-05 | 7.46633e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 693.958 | 0.0656695 | 1354.54ms | 4604 | 4890 | 84419.1 | 6327.06 | 0.0366582 | 7.40025 | 28.5111 | 5.6414 | 0.00659953 | 0.000126546 | 7.56433e-05 | 2(Loss) | true |
| simdjson (reflection) STATISTICAL TIE | 665.619 | 0.0587798 | 1390.56ms | 4604 | 1280 | 19243.6 | 6596.44 | 0.204742 | 7.77853 | 27.982 | 5.37011 | 0.00520913 | 0.000104868 | 4.53071e-05 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 664.823 | 0.0320821 | 1389.49ms | 4604 | 4890 | 21953 | 6604.34 | 0.202469 | 7.71908 | 32.1764 | 6.55995 | 0.00663036 | 0.000154485 | 5.81872e-05 | 3(Tie) | true |
| simdjson (ondemand) | 524.668 | 0.0344869 | 1566.57ms | 4604 | 2560 | 21323 | 8368.56 | 0.0969722 | 9.83565 | 35.4386 | 7.1173 | 0.00801579 | 0.000159763 | 8.64567e-05 | 5(Loss) | true |
