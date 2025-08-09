#pragma once
#include <string>
std::string website = R""""(<!DOCTYPE html>
<html>
    <head>
        <title>Tic Tac Toe</title>
        <style>
            .row div {
                padding: 10px;
                border: 1px solid black;
                height: 30px;
                width: 30px;
                float: left;
            }
            .row {
                clear: both;
            }
        </style>
    </head>

    <body>
        <p>Do you want to play tictactoe?</p>
        Click here to play<br/>
        <div>
            <div class="row">
                <div id="0_0" onclick="place(this)"></div>
                <div id="1_0" onclick="place(this)"></div>
                <div id="2_0" onclick="place(this)"></div>
            </div>
        </div>
        <div>
            <div class="row">
                <div id="0_1" onclick="place(this)"></div>
                <div id="1_1" onclick="place(this)"></div>
                <div id="2_1" onclick="place(this)"></div>
            </div>
        </div>
        <div>
            <div class="row">
                <div id="0_2" onclick="place(this)"></div>
                <div id="1_2" onclick="place(this)"></div>
                <div id="2_2" onclick="place(this)"></div>
            </div>
        </div>
        <script>
            var currentPlayer = "O";
            function place(box)
            {
                if( box.innerText != "") return;
                box.innerText = currentPlayer;
                currentPlayer == "O" ? currentPlayer = "X" : currentPlayer = "O";
                checkGameBoard()

            }

            function checkGameBoard()
            {
                for( var i = 0; i <= 2; i++ )
            {
                var first  = document.getElementById("0_" + i).innerText;
                var second = document.getElementById("1_" + i).innerText;
                var third  = document.getElementById("2_" + i).innerText;

                if( first == "") continue;
                if( first == second && first == third ) { alert("WINNER"); }
            }

            var firstD1  = document.getElementById("0_0").innerText;
            var secondD1 = document.getElementById("1_1").innerText;
            var thirdD1  = document.getElementById("2_2").innerText;

            if(firstD1 != "" && firstD1 == secondD1 && firstD1 == thirdD1)
            {
                alert("WINNER!");
            }

            var firstD2  = document.getElementById("0_2").innerText;
            var secondD2 = document.getElementById("1_1").innerText;
            var thirdD2  = document.getElementById("2_0").innerText;

            if(firstD2 != "" && firstD2 == secondD2 && firstD2 == thirdD2)
            {
                alert("WINNER!");
            }
            }
        </script>
    </body>

</html>)"""";