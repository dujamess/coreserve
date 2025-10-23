/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HttpMethod.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 00:35:46 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/04/24 21:06:12 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <iostream>

class Client;

class HttpMethod {
public:
    HttpMethod();
    HttpMethod(const HttpMethod& obj);
    virtual void method_process(Client &client) = 0;
    virtual HttpMethod* clone() const = 0;
    virtual ~HttpMethod();
};
